import easyocr
import Levenshtein
import re
from pathlib import Path


def limpar_texto(texto):
    texto = re.sub(r'[^A-Za-z0-9]', '', texto)  # expressao regular
    return texto.upper().strip()


def filtrar_placa(lista_textos):
    padrao_placa = re.compile(r'^[A-Z]{3}\d{4}$', re.IGNORECASE)  # expressao regular
    for txt in lista_textos:
        txt_limpo = limpar_texto(txt)
        if padrao_placa.match(txt_limpo):
            return txt_limpo

    if lista_textos:
        return limpar_texto(lista_textos[-1])
    else:
        return ""


textosCorretos = {
    "img1.png": "AYO9034",
    "img2.png": "AZJ6991",
    "img3.png": "FBZ9581",
    "img4.png": "HPM9362",
    "img5.png": "JGZ3298",
    "img6.png": "JOG9221",
    "img7.png": "JPQ9870",
    "img8.png": "JQV5526",
    "img9.png": "JRD2238",
    "img10.png": "JSK5419",
}

reader = easyocr.Reader(['pt']) # 'pt' para português, pode colocar 'en' para inglês, etc.

totalCaracteres = 0
totalErros = 0

# Diretório base = onde está o script erroOCR.py. Estava dando erro quando executado de outra pasta.
BASE_DIR = Path(__file__).resolve().parent.parent.parent  
PASTA_IMAGENS = BASE_DIR / "ImagensTestes" / "testesErros"

for nomeImagem, textoCorreto in textosCorretos.items():
    caminhoImagem = PASTA_IMAGENS / nomeImagem
    resultado = reader.readtext(str(caminhoImagem), detail=0)

    textoReconhecido = filtrar_placa(resultado)

    textoReconhecidoLimpo = limpar_texto(textoReconhecido)
    textoCorretoLimpo = limpar_texto(textoCorreto)

    distancia = Levenshtein.distance(textoCorretoLimpo, textoReconhecidoLimpo)
    totalErros += distancia
    totalCaracteres += len(textoCorretoLimpo)

    print(f"{nomeImagem} -> CER: {distancia/len(textoCorretoLimpo):.2%}")
    print(f"Reconhecido: {textoReconhecido}")
    print(f"Esperado:    {textoCorreto}")
    print("---")

cerMedio = totalErros / totalCaracteres
print(f"\nCharacter Error Rate (CER) média: {cerMedio:.2%}")
