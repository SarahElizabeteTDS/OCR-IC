# Teste 3 – OCR em Tempo Real com Câmera e PaddleOCR

## Objetivo

Testar a capacidade da biblioteca **PaddleOCR** de reconhecer textos em tempo real capturados pela webcam do computador.

## Descrição do Processo

Neste experimento, foi desenvolvida uma aplicação que utiliza a câmera do dispositivo para capturar imagens em tempo real. O objetivo é avaliar o desempenho da biblioteca PaddleOCR em situações dinâmicas, onde o texto pode variar em posição, iluminação e outros fatores.

### Bibliotecas utilizadas:

- **PaddleOCR**: reconhecimento de texto.
- **OpenCV**: captura de vídeo e anotação dos frames.
- **NumPy**: manipulação dos pontos de contorno das caixas delimitadoras.

## Etapas do Processo

1. **Inicialização do leitor OCR**  
   O leitor do PaddleOCR foi configurado com suporte ao idioma português
   
2. **Abertura da câmera**  
   A câmera padrão do sistema foi selecionada com o comando:  
   ```python
   cv2.VideoCapture(0)

2. **Abertura da câmera**  
   A câmera padrão do sistema foi selecionada com o comando:  
   ```python
   cv2.VideoCapture(0)

3. **Processamento em tempo real** 
    Um laço de repetição infinito (`while True`) foi utilizado para capturar cada novo frame da câmera. A cada iteração:

    - O frame atual foi convertido para RGB, já que o **PaddleOCR** trabalha com este formato.
    - O método `predict()` retornou uma lista contendo uma lista aninhada com:
    - **`rec_texts`**: lista de textos reconhecidos.
    - **`rec_scores`**: lista de níveis de confiança.
    - **`rec_polys`**: lista de polígonos delimitando as regiões dos textos.
    - Os resultados com nível de confiança superior a **0.75** foram considerados válidos e, para cada um deles:
    - Um polígono verde foi desenhado ao redor da área detectada.
    - O texto reconhecido e sua respectiva confiança foram exibidos acima da caixa.

4. **Processamento em tempo real** 

    O vídeo com os textos detectados e destacados foi exibido em tempo real em uma janela chamada **"OCR em tempo real - PaddleOCR"**.

5. **Processamento em tempo real** 

    O programa foi configurado para encerrar o processamento quando a tecla **"q"** fosse pressionada.  
    Ao sair, a câmera foi liberada e todas as janelas abertas pelo OpenCV foram fechadas corretamente.

## Código utilizado

O código utilizado pode ser encontrado dentro do diretório:  
`OCR-GITLAB/TestesPaddleOCR/TesteTres/testeTres.py`