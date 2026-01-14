## Relatório do Código de OCR com PaddleOCR e Cálculo de CER

## Objetivo

O código tem como objetivo realizar o **Reconhecimento Óptico de Caracteres (OCR)** em um conjunto de imagens de placas de veículos, utilizando o **PaddleOCR**. O processo inclui a extração automatizada do *ground truth* (texto correto) a partir do dataset YOLO e o cálculo do **Character Error Rate (CER)** para avaliar a precisão do reconhecimento.

---

## Funcionamento do Pipeline

### Importação e Dependências

O *script* utiliza as seguintes bibliotecas principais:

* **`paddleocr`:** Biblioteca principal para o reconhecimento de texto (OCR).
* **`Roboflow`:** Utilizada para conectar, baixar e estruturar o dataset de teste (`placas-brasil-no2nm-vty6r`).
* **`Levenshtein`:** Essencial para calcular a distância de edição entre o texto reconhecido e o texto correto, base do cálculo do CER.
* **`Path` e `re`:** Usadas para manipular caminhos de arquivo e realizar expressões regulares (limpeza e filtragem).

### Aquisição e *Ground Truth*

* **Conexão Roboflow:** O dataset é baixado automaticamente via **API Key** e estruturado no formato YOLOv8.
* **Extração de Texto Correto:** O *script* aprimorado lê os arquivos de anotação **`.txt`** do YOLO. Ele extrai o último elemento de cada linha (que representa o texto da placa) e o armazena no dicionário `textosCorretos`.

### Funções de Limpeza e Filtragem

O código utiliza as mesmas funções padronizadas para garantir a consistência dos resultados:

* **`limpar_texto`:** Remove caracteres não alfanuméricos e padroniza todo o texto para **maiúsculas**.
* **`filtrar_placa`:** Aplica uma expressão regular (`re.compile`) específica para **placas brasileiras** (padrões tradicional `AAA0000` e Mercosul `ABC1D23`).

### Execução do OCR (PaddleOCR)

1.  **Inicialização:** O `PaddleOCR` é inicializado com a língua **Português (`lang='pt'`)** e a opção `use_textline_orientation=True` para melhorar a precisão.
2.  **Processamento:** Para cada imagem, o método `ocr.predict()` é chamado. O PaddleOCR realiza as etapas internas de pré-processamento, detecção e reconhecimento.
3.  **Resultado:** O texto detectado (`rec_texts`) é extraído e enviado para a função `filtrar_placa` para normalização.

### Cálculo da Métrica (CER)

* **Distância de Levenshtein:** A distância é calculada entre o texto correto limpo e o texto reconhecido limpo.
* **Character Error Rate (CER):** O CER individual de cada imagem é calculado pela fórmula:
    $$
    CER = \frac{\text{distância de Levenshtein}}{\text{comprimento do texto correto}}
    $$
* **Resultado Final:** O *script* exibe o CER individual e, ao final, o **CER médio total** para o conjunto analisado.

---

## Desafios de Precisão

O desempenho do OCR é sensível a ruídos, variações de luz e ângulo. A eficácia do sistema reside na combinação do modelo avançado do PaddleOCR com a **filtragem robusta** (`filtrar_placa`) que garante que apenas o texto alfanumérico no formato de placa seja considerado na métrica final de CER.