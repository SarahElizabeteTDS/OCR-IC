import easyocr
import Levenshtein
import cv2
import re
import os
from pathlib import Path
from roboflow import Roboflow
import numpy as np


def limpar_texto(texto):
    """Remove caracteres não alfanuméricos e converte para maiúsculo"""
    texto = re.sub(r'[^A-Za-z0-9]', '', texto)
    return texto.upper().strip()




def filtrar_placa(lista_textos):
    """Filtra o texto reconhecido que se parece com uma placa"""
    padrao_placa = re.compile(r'^[A-Z]{3}\d{4}$|^[A-Z]{3}\d[A-Z]\d{2}$', re.IGNORECASE)
    for txt in lista_textos:
        txt_limpo = limpar_texto(txt)
        if padrao_placa.match(txt_limpo):
            return txt_limpo
    # Se não achar padrão de placa, retorna o último reconhecido
    if lista_textos:
        return limpar_texto(lista_textos[-1])
    return ""




def preprocessar_imagem(caminho):
    """Converte em escala de cinza + binarização simples + reconversão pra RGB"""
    img = cv2.imread(str(caminho))
    if img is None:
        return None
    gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)
    _, binaria = cv2.threshold(gray, 0, 255, cv2.THRESH_BINARY + cv2.THRESH_OTSU)
    img_rgb = cv2.cvtColor(binaria, cv2.COLOR_GRAY2RGB)
    return img_rgb


API_KEY = "*Chave da API*" #VOCE DEVE COLOCAR SUA CHAVE AQUI


rf = Roboflow(api_key=API_KEY)
project = rf.workspace().project("placas-brasil-no2nm-vty6r")
dataset = project.version(1).download("yolov8")


BASE_PATH = Path(dataset.location)
IMAGES_PATH = BASE_PATH / "train" / "images"


textosCorretos = {}


for img_path in IMAGES_PATH.glob("*.*"):
    nome_img = img_path.name
    # Pega o que vem antes do "_png" ou "_jpg" como a placa esperada
    texto_placa = re.sub(r'_png.*|_jpg.*', '', img_path.stem)
    texto_limpo = limpar_texto(texto_placa)
    if texto_limpo:
        textosCorretos[nome_img] = texto_limpo


print(f"Total de imagens detectadas: {len(textosCorretos)}")


reader = easyocr.Reader(['en'])  # usa inglês, reconhece melhor placas
totalCaracteres = 0
totalErros = 0


for nomeImagem, textoCorreto in list(textosCorretos.items())[:10]:  # limite p/ teste
    caminhoImagem = IMAGES_PATH / nomeImagem


    print(f"\nOCR teste em {nomeImagem}...")


    img_processada = preprocessar_imagem(caminhoImagem)
    if img_processada is None:
        print("Erro ao carregar imagem.")
        continue


    resultado = reader.readtext(img_processada, detail=0)
    print(f"→ OCR retornou: {resultado}")


    textoReconhecido = filtrar_placa(resultado)
    textoReconhecidoLimpo = limpar_texto(textoReconhecido)
    textoCorretoLimpo = limpar_texto(textoCorreto)


    if not textoCorretoLimpo:
        continue


    distancia = Levenshtein.distance(textoCorretoLimpo, textoReconhecidoLimpo)
    totalErros += distancia
    totalCaracteres += len(textoCorretoLimpo)


    print(f" → OCR:  {textoReconhecidoLimpo}")
    print(f" → GT:   {textoCorretoLimpo}")
    if len(textoCorretoLimpo) > 0:
        print(f" → CER:  {distancia/len(textoCorretoLimpo):.2%}")
    print("---")


if totalCaracteres > 0:
    cerMedio = totalErros / totalCaracteres
    print(f"\nCharacter Error Rate (CER) médio: {cerMedio:.2%}")
else:
    print("Nenhum texto válido foi processado.")
