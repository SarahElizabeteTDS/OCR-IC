# Teste de Desempenho de Bibliotecas OCR

> OS CÓDIGOS UTILIZADOS PODEM SER ENCONTRADOS EM ../Testes(nomeBilioteca)/TesteErrosDataset

Este documento descreve a metodologia e o pipeline de um teste de desempenho entre diferentes bibliotecas de Reconhecimento Óptico de Caracteres (OCR), focado na extração de placas veiculares.

---

## Dataset e Padronização

* **Fonte:** Roboflow (projeto *placas-brasil-no2nm-vty6r*).
* **Estrutura:** Imagens e anotações no formato **YOLO**.
* **Diretórios Utilizados:**
    * `/datasets/placas-brasil-no2nm-vty6r/train/images`
    * `/datasets/placas-brasil-no2nm-vty6r/train/labels`
* **Padronização:** O código foi atualizado para **ler automaticamente** o dataset Roboflow, utilizando autenticação por **API Key**, leitura de diretórios e extração dos textos corretos (*ground truth*) dos arquivos de anotação `.txt`.

---

## Objetivo e Fluxo de Trabalho

O objetivo é padronizar e automatizar o processo de teste, garantindo um fluxo uniforme entre as bibliotecas:

1. **Leitura Unificada** dos dados de entrada (dataset Roboflow).
2. **Extração Automatizada** dos textos corretos a partir das anotações YOLO.
3. **Filtragem e Normalização** dos textos reconhecidos.
4. **Cálculo Automático da Métrica de Desempenho (CER)**.

---

## Alterações Principais e Funções

| Nº | Alteração | Descrição |
| :--- | :--- | :--- |
| 1 | **Padronização do Dataset** | Autenticação por API Key, leitura automática de diretórios e extração de *ground truth* dos arquivos `.txt`. |
| 2 | **`filtrar_placa` Aprimorada** | Reconhece os padrões de placas tradicional (`ABC1234`) e Mercosul (`ABC1D23`). |
| 3 | **Funções Auxiliares** | Scripts utilizam as mesmas funções (`limpar_texto`, `calcular_CER`, `filtrar_placa`), mantendo o fluxo uniforme. |

---

## Métrica Utilizada: Character Error Rate (CER)

O CER mede a quantidade de erros por caractere no reconhecimento.

**Fórmula:**
$$
CER = \frac{nº\_de\_erros}{nº\_total\_de\_caracteres}
$$

A **distância de Levenshtein** é usada para calcular o número de erros (inserções, deleções ou substituições) entre o texto reconhecido e o texto esperado.

---

## Pipeline de Processamento

### 1. Carregamento e Leitura
* Autenticação e download do dataset via API Key.
* Leitura dos diretórios `train/images` e `train/labels`.
* O texto correto é extraído do `.txt` YOLO correspondente e armazenado como *ground truth*.

### 2. Execução do OCR e Pré-Processamento
* As imagens são processadas por **EasyOCR**, **PaddleOCR** e **TesseractOCR**.
* A função `preprocessar_imagem` aplica:
    * Conversão para tons de cinza (`cv2.cvtColor`).
    * Binarização com método de Otsu (`cv2.threshold`) para forte contraste.
    * Conversão final para **RGB (3 canais)** e tipo `uint8`.

> **Nota sobre EasyOCR e CRNN:** O **EasyOCR** utiliza **CRNNs** que esperam imagens **RGB (3 canais)**, não binarizadas em 1 canal. O erro inicial de enviar imagens em *grayscale* ou binarizadas resultava em perda de informação visual crucial e reconhecimento falho. A conversão final para RGB resolveu este problema.

### 3. Filtragem e Normalização
* **Regex** aplicada para selecionar apenas padrões válidos de placas:
    ```regex
    ^[A-Z]{3}\d{4}$ | ^[A-Z]{3}\d[A-Z]\d{2}$
    ```
* Remoção de caracteres especiais e conversão para maiúsculas.

### 4. Cálculo do CER
* Comparação caractere a caractere (Levenshtein) entre o resultado filtrado e o texto correto (*ground truth*).
* Média final calculada para todo o dataset.

---

## Resultados: 

| OCR | Tempo de Execução | CER |
| :--- | :--- | :--- |
| Tesseract | 2 min e 29 s | 122.353% |
| EasyOCR | 1 min e 40 s | 35.71% |
| PaddleOCR | 19 min e 30 s | 32.11% |

---

## Principais Causas da Diferença Brusca

1. **Modelo de Rede Neural:** A diferença na arquitetura (Tesseract é mais tradicional; EasyOCR/PaddleOCR usam redes profundas como **CRNN** ou similares) afeta a robustez a ruído e distorções.
2. **Pré-Processamento:** A forma como a biblioteca lida internamente com o pré-processamento (e a compatibilidade com o pré-processamento externo via OpenCV) é crítica, como visto no problema dos canais **RGB/Grayscale** com o EasyOCR.
3. **Treinamento do Modelo:** O *dataset* e a metodologia usados para treinar os modelos de cada biblioteca influenciam diretamente sua precisão em casos específicos como placas (caracteres fixos e fundo estruturado).

> EasyOCR e PaddleOCR geralmente utilizam modelos de aprendizado profundo mais modernos e complexos (como combinações de modelos de detecção e reconhecimento de texto baseados em redes neurais), que são mais robustos e precisos em cenários variados. Diferentemente do TesseractOCR.

---

**Resumo**:
* **Melhor acurácia**: PaddleOCR
* **Melhor velocidade**: EasyOCR
* **Compromisso entre precisão e robustez**: EasyOCR

>>Tesseract muitas vezes exige um pré-processamento manual e cuidadoso da imagem (ex: ajuste de contraste, rotação) para atingir sua melhor precisão.