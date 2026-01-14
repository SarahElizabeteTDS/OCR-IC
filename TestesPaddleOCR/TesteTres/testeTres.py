import cv2
from paddleocr import PaddleOCR
import numpy as np

# Inicializa o OCR com idioma português
ocr = PaddleOCR(use_textline_orientation=True, lang='pt') # 'pt' para português, pode colocar 'en' para inglês, etc.
#Ele não reconhece acentuação gráfica
#Mudei o "use_angle_cls" para "use_textline_orientation", pois o primeiro será descontinuado em breve
# Abre a webcam
cap = cv2.VideoCapture(0)

while True:
    ret, frame = cap.read()
    if not ret:
        print("Erro ao capturar vídeo")
        break

    # Converte frame para RGB
    frame_rgb = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)

    # Executa OCR
    resultado = ocr.predict(frame_rgb)

    if resultado:
        pagina = resultado[0]

        rec_texts = pagina['rec_texts']
        rec_scores = pagina['rec_scores']
        rec_polys = pagina['rec_polys']

        for texto, confianca, poly in zip(rec_texts, rec_scores, rec_polys):
            if confianca > 0.75:
                pts = poly.astype(int)

                # Desenha polígono
                cv2.polylines(frame, [pts], isClosed=True, color=(0, 255, 0), thickness=2)

                # Posição do texto
                x, y = pts[0]
                cv2.putText(frame, f"{texto}", (x, y - 10),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0, 0, 255), 2)
                cv2.putText(frame, f"{confianca:.2f}", (x, y - 30),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.7, (255, 0, 0), 2)

    # Mostra o resultado
    cv2.imshow("OCR em tempo real - PaddleOCR", frame)

    # Sai se apertar 'q'
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

# Libera tudo
cap.release()
cv2.destroyAllWindows()