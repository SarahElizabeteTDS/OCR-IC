# Teste 2 – Reconhecimento Óptico de Caracteres com Tesseract OCR (C++)

## Objetivo

Avaliar a capacidade da biblioteca **Tesseract OCR** integrada com **OpenCV** de realizar a extração de texto em uma imagem colorida contendo caracteres em **inglês**.  
Este teste visa analisar a precisão do OCR em imagens com fundo colorido, como placas ou documentos.

---

## Descrição do Processo

Neste teste, foi desenvolvido um programa em **C++** utilizando a API nativa do Tesseract para realizar OCR em uma imagem.  
O fluxo foi dividido nas seguintes etapas:

### 1. Estrutura de Resultados
- Não foi criada uma struct formal, mas o programa captura:
    - `word`: texto detectado;
    - `conf`: confiança do Tesseract (0–100);
    - `x1, y1, x2, y2`: coordenadas da **bounding box** (canto superior esquerdo até canto inferior direito).

### 2. Por Que a Limpeza da Imagem Foi Necessária
A "limpeza" ou pré-processamento da imagem foi crucial porque resolveu problemas de **incompatibilidade de dados** entre a forma como o OpenCV lia a imagem e a forma como o Tesseract esperava recebê-la.

O problema se resumia a dois pontos principais:

#### A. Estabilidade na Leitura do Arquivo (Foco no Tesseract)
- O Tesseract depende internamente da biblioteca Leptonica para lidar com formatos de imagem.
- Em alguns ambientes Linux/C++ complexos, a leitura direta do arquivo PNG (pixRead) pode falhar silenciosamente, resultando em dados corrompidos.
- **Solução:** Usar o OpenCV para ler a imagem (`cv::imread`) e passar a matriz de dados diretamente para o Tesseract (`ocr.SetImage(uchar*...)`), garantindo estabilidade.

#### B. Normalização do Formato de Dados (Foco no OCR)
- O Tesseract funciona com imagens coloridas (3 canais), mas obtém melhores resultados com **imagens monocanal (1 canal)**.
- **Escala de Cinza (`cv::cvtColor`)**: remove informações de cor e mantém apenas o contraste entre texto e fundo.
- **Binarização (`cv::threshold`)**: foi testada, mas simplificava demais os contornos das letras, gerando erros. Por isso, no código final, apenas a escala de cinza foi usada.

**Resumo:** A limpeza transforma os dados da imagem em um formato confiável e otimizado para o OCR, evitando falhas e melhorando a acurácia.

---

### 3. Carregamento e Pré-processamento da Imagem
- A imagem colorida é carregada com OpenCV:
```cpp
cv::Mat original_color_img = cv::imread(imagePath, cv::IMREAD_COLOR);
```
- Cria-se uma versão em escala de cinza para o OCR:
```cpp
cv::cvtColor(original_color_img, gray_img, cv::COLOR_BGR2GRAY);
```

### 4. Inicialização do Tesseract
- Instancia-se TessBaseAPI e inicializa o idioma inglês:
```cpp
tesseract::TessBaseAPI ocr;
ocr.Init(NULL, "eng");
```

### 5.Execução palavra por palavra
- A imagem em escala de cinza é passada para o Tesseract:
```cpp
ocr.SetImage((uchar*)gray_img.data, gray_img.cols, gray_img.rows, gray_img.channels(), gray_img.step1());
```
- Executa o reconhecimento
```cpp
ocr.Recognize(0);
```
- Um ResultIterator percorre cada palavra detectada (RIL_WORD) e extrai:

    - Texto (GetUTF8Text)
    - Confiança (Confidence)
    - Coordenadas da bounding box (BoundingBox)

### 6. Desenho e Visualização
- É criada uma cópia colorida para desenhar os resultados:
```cpp
original_color_img.convertTo(drawing_img, CV_8UC3);
```
- Para cada palavra detectada:
  - Retângulo verde em torno do texto:
      ```cpp
      cv::rectangle(drawing_img, cv::Point(x1, y1), cv::Point(x2, y2), cv::Scalar(0, 255, 0), 2);
      ```
  - Texto vermelho sobre a imagem:
    ```cpp
    cv::putText(drawing_img, word, cv::Point(x1, y1 + 20), cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 0, 255), 2);    
    ```

### 7. Salvamento do Resultado
- A imagem final com as palavras detectadas é salva
```cpp
cv::imwrite(outputPath, drawing_img);
```

### 8. Encerramento e liberação de recursos
-   Finaliza o uso do Tesseract
```cpp
ocr.End();
```

### 9. Observações

- OCR por palavra garante maior granularidade (nível de detalhamento em uma análise, quanto maior a granularidade, maior o nível de detalhamento).

- Pré-processamento em escala de cinza é essencial para estabilidade e precisão.

- É possível adaptar o idioma e o nível de iteração (RIL_TEXTLINE, RIL_BLOCK) conforme a necessidade.