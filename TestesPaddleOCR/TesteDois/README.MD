# Teste 2 – Detecção e Visualização Gráfica com PaddleOCR

## Objetivo

Realizar o reconhecimento de texto em uma imagem e apresentar **visualmente** os resultados por meio de marcações na própria imagem processada, utilizando a biblioteca **PaddleOCR**.

---

## Descrição do Processo

Neste teste, a biblioteca **PaddleOCR** foi empregada para realizar o reconhecimento óptico de caracteres em uma imagem com informações textuais. O foco está na **visualização gráfica dos resultados**, destacando os textos detectados diretamente na imagem processada.

### Bibliotecas utilizadas:
- **PaddleOCR**: detecção e reconhecimento de texto.
- **OpenCV**: carregamento da imagem, desenho das caixas e textos.
- **Matplotlib**: exibição e salvamento da imagem final.

---

## Etapas do Processo

1. **Inicialização do leitor OCR**  
   O leitor do PaddleOCR foi configurado para reconhecer textos em **português**, com suporte à classificação de ângulo (`use_angle_cls=True`).

2. **Carregamento da imagem**  
   A imagem **`imagem.png`** foi carregada com `cv2.imread()`.

3. **Execução do OCR**  
   A função `ocr.predict()` retorna uma lista aninhada contendo:
   - As **coordenadas** (polígonos) dos textos detectados;
   - O **conteúdo textual** reconhecido;
   - O **grau de confiança** da detecção.

4. **Desenho das caixas e textos**  
   Usando OpenCV, são desenhadas:
   - **Caixas poligonais ao redor dos textos detectados**;
   - Os **textos reconhecidos** posicionados próximos às caixas.

5. **Exibição e salvamento da imagem**  
   A imagem é convertida de BGR (OpenCV) para RGB (Matplotlib) para exibição correta, exibida e salva como `resultado.png`.

---

## Código utilizado

O código fonte deste teste está localizado em:  
TestesPaddleOCR/TesteDois/testeDois.py

---

## Imagem utilizada

- `ImagensTestes/testesDois/imagem.png` (deve estar presente no mesmo diretório do script ou referenciada corretamente)

---

## Requisitos para execução

Instale os pacotes necessários:

```bash
pip install paddleocr
pip install paddlepaddle
pip install matplotlib opencv-python numpy

