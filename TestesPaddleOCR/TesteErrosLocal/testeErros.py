from paddleocr import PaddleOCR
import Levenshtein
import os
import re
from pathlib import Path

def limpar_texto(texto):
    texto = re.sub(r'[^A-Za-z0-9]', '', texto)  # expressão regular = regex
    #sub deriva de substituição re de regex
    return texto.upper().strip()

def filtrar_placa(lista_textos):
    padrao_placa = re.compile(r'^[A-Z]{3}\d{4}$', re.IGNORECASE)  # expressão regular
    #regex compile, basicamente guarda o padrão em um objeto
    for txt in lista_textos:
        txt_limpo = limpar_texto(txt)
        if padrao_placa.match(txt_limpo):
            return txt_limpo
    if lista_textos:
        return limpar_texto(lista_textos[-1])
    else:
        return "" 

# Placas corretas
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

# Inicializa PaddleOCR 
ocr = PaddleOCR(use_textline_orientation=True, lang='pt') # 'pt' para português, pode colocar 'en' para inglês, etc.

totalCaracteres = 0
totalErros = 0

for nomeImagem, textoCorreto in textosCorretos.items():
    BASE_DIR = Path(__file__).resolve().parent.parent.parent  
    PASTA_IMAGENS = BASE_DIR / "ImagensTestes" / "testesErros"

    caminhoImagem = os.path.join(PASTA_IMAGENS, nomeImagem)
    
    # Resultado do PaddleOCR
    resultado = ocr.predict(caminhoImagem)

    # Extrair apenas os textos do resultado
    textos_detectados = resultado[0]['rec_texts']
    scores_detectados = resultado[0]['rec_scores']  # caso queira usar confiança

    textoReconhecido = filtrar_placa(textos_detectados)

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
