from paddleocr import PaddleOCR
from roboflow import Roboflow
import Levenshtein
import re
import os
from pathlib import Path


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
    if lista_textos:
        return limpar_texto(lista_textos[-1])
    return ""


# === Conexão com o Roboflow ===
API_KEY = "*Chave da API*"  

rf = Roboflow(api_key=API_KEY)
project = rf.workspace().project("placas-brasil-no2nm-vty6r")
dataset = project.version(1).download("yolov8")


# Caminhos principais
BASE_PATH = Path(dataset.location)
IMAGES_PATH = BASE_PATH / "train" / "images"
LABELS_PATH = BASE_PATH / "train" / "labels"


# === Mapeamento imagem → texto correto ===
textosCorretos = {}


# Lê os arquivos .txt do YOLO
for label_file in LABELS_PATH.glob("*.txt"):
    nome_img = label_file.stem + ".jpg"
    with open(label_file, "r", encoding="utf-8") as f:
        linhas = f.readlines()
        if not linhas:
            continue
        for linha in linhas:
            partes = linha.strip().split()
            if len(partes) >= 6:
                texto = partes[-1]
                textosCorretos[nome_img] = limpar_texto(texto)
                break  # considera apenas a primeira placa


# Garante que todas as imagens tenham algum texto associado
for img_path in IMAGES_PATH.glob("*.*"):
    nome_img = img_path.name
    if nome_img not in textosCorretos:
        texto_placa = img_path.stem
        texto_placa = re.sub(r'_(png|jpg|jpeg|image|img).*', '', texto_placa, flags=re.IGNORECASE)
        texto_limpo = limpar_texto(texto_placa)
        if texto_limpo:
            textosCorretos[nome_img] = texto_limpo


print(f"Total de imagens com labels: {len(textosCorretos)}")


# === Inicializa o PaddleOCR ===
ocr = PaddleOCR(use_textline_orientation=True, lang='pt')


totalCaracteres = 0
totalErros = 0


for nomeImagem, textoCorreto in list(textosCorretos.items())[:10]:  
    caminhoImagem = IMAGES_PATH / nomeImagem
    if not caminhoImagem.exists():
        continue


    try:
        resultado = ocr.predict(str(caminhoImagem))
        textos_detectados = resultado[0]['rec_texts']
    except Exception as e:
        print(f"Erro ao processar {nomeImagem}: {e}")
        continue


    textoReconhecido = filtrar_placa(textos_detectados)
    textoReconhecidoLimpo = limpar_texto(textoReconhecido)
    textoCorretoLimpo = limpar_texto(textoCorreto)


    if not textoCorretoLimpo:
        continue


    distancia = Levenshtein.distance(textoCorretoLimpo, textoReconhecidoLimpo)
    totalErros += distancia
    totalCaracteres += len(textoCorretoLimpo)


    print(f"{nomeImagem}:")
    print(f" → OCR:  {textoReconhecidoLimpo}")
    print(f" → GT:   {textoCorretoLimpo}")
    print(f" → CER:  {distancia/len(textoCorretoLimpo):.2%}")
    print("---")


# === Resultado final ===
if totalCaracteres > 0:
    cerMedio = totalErros / totalCaracteres
    print(f"\nCharacter Error Rate (CER) médio: {cerMedio:.2%}")
else:
    print("Nenhum texto válido foi processado.")


