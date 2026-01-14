# Teste 1 – Reconhecimento Óptico de Caracteres com Tesseract OCR (C++)

## Objetivo

Avaliar a capacidade da biblioteca **Tesseract OCR** integrada com **Leptonica** de realizar a extração de texto em uma imagem contendo conteúdo em **português**. Este teste visa comparar os resultados do Tesseract com os obtidos em outras bibliotecas de OCR.

---

## Descrição do Processo

Neste teste, foi desenvolvido um programa em **C++** utilizando a API nativa do Tesseract para realizar OCR em uma imagem. O fluxo foi dividido nas seguintes etapas:

### 1. Estrutura de Resultados

Foi definida uma estrutura (`struct OCRResult`) para armazenar os dados do reconhecimento, contendo:

* `text`: Texto detectado.
* `confidence`: Confiança do Tesseract (0–100).
* `x1, y1, x2, y2`: Coordenadas da **bounding box** (canto superior esquerdo até canto inferior direito).

### 2. Inicialização do Tesseract

* Foi criada uma instância da classe `TessBaseAPI`.
* O idioma foi definido a partir dos argumentos recebidos pelo programa (padrão: **português – `por`**).
* A inicialização foi feita com:
    ```cpp
    api->Init(NULL, lang.c_str())
    ```
    onde `NULL` indica que o Tesseract utilizará o caminho padrão do *tessdata*.

### 3. Carregamento da Imagem

A imagem utilizada foi `imagemsprite.jpeg`, localizada em:
`/OCR/ImagensTestes/testesUm/imagemsprite.jpeg`

A leitura foi feita com a biblioteca Leptonica:
```cpp
Pix* image = pixRead(imagePath);