from paddleocr import PaddleOCR
import cv2
import matplotlib.pyplot as plt
import numpy as np

ocr = PaddleOCR(use_textline_orientation=True, lang='pt')  # 'pt' para português, pode colocar 'en' para inglês, etc.
#Troquei o comando porque ele será descontinuado em breve

# Carrega a imagem
caminho_imagem = "../../ImagensTestes/TestesDois/imagem.png"
img = cv2.imread(caminho_imagem)

# Executa OCR
resultado = ocr.predict(img)
pagina = resultado[0]

#Tive que fazer isso, pois estava obtendo o resultado como um dicionário
rec_texts = pagina['rec_texts']
rec_scores = pagina['rec_scores']
rec_polys = pagina['rec_polys']

for texto, conf, poly in zip(rec_texts, rec_scores, rec_polys):
    # poly é um numpy(fornece suporte para arrays e matrizes multidimensionais) array shape (4, 2) com os pontos da caixa
    pts = poly.astype(int)

    # Desenha o polígono na imagem
    cv2.polylines(img, [pts], isClosed=True, color=(0, 255, 0), thickness=2)

    # Coloca o texto na posição do primeiro ponto da caixa (top-left)
    x, y = pts[0]
    cv2.putText(img, texto, (x, y - 10),
                cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0, 0, 255), 2)
    
# Converte BGR para RGB para exibir corretamente
plt.imshow(cv2.cvtColor(img, cv2.COLOR_BGR2RGB))
plt.axis('off')
plt.savefig('resultado.png')

