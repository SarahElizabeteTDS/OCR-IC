# Relatório do Código de OCR com EasyOCR e Cálculo de CER (Dataset Roboflow)

## Objetivo

O código tem como objetivo realizar o **Reconhecimento Óptico de Caracteres (OCR)** em um conjunto de imagens de placas de veículos, utilizando um **dataset real do Roboflow**. O foco é comparar o texto reconhecido com o texto esperado (*ground truth*) e calcular o **Character Error Rate (CER)**, que serve como métrica de qualidade do reconhecimento caractere a caractere.

---

## Funcionamento do Pipeline

### 1. Inicialização e Aquisição de Dados

* **Roboflow:** O código utiliza a biblioteca `roboflow` e uma chave de API para baixar automaticamente o dataset de placas (`placas-brasil-no2nm-vty6r`).
* **Extração do *Ground Truth*:** O texto correto de cada placa (*ground truth*) é extraído dos nomes dos arquivos de imagem (Ex.: `ABC1D23_png...`) e armazenado no dicionário `textosCorretos`.
* **EasyOCR Reader:** É inicializado o `easyocr.Reader` configurado para reconhecer a língua **inglesa (`'en'`)**, que geralmente oferece um melhor desempenho para o formato alfanumérico estrito das placas.

### 2. Funções Essenciais

#### Função `preprocessar_imagem` (CV2)
Esta função é crucial para preparar a imagem para o EasyOCR:
1. Converte a imagem para **escala de cinza**.
2. Aplica **binarização** usando o método de Otsu (`cv2.THRESH_OTSU`) para maximizar o contraste entre o texto e o fundo.
3. **Reconverte a imagem binarizada para o formato RGB (3 canais)**.
> **Motivo da Reconversão:** Esta etapa é vital, pois os modelos de Deep Learning do EasyOCR (CRNN) esperam uma entrada de 3 canais (RGB), e não a saída de 1 canal (Grayscale) da binarização.

#### Função `limpar_texto` (Regex)
* **Finalidade:** Remove tudo que não for letras ou números (`[^A-Za-z0-9]`).
* **Padronização:** Converte o texto para **letras maiúsculas** e remove espaços em branco, garantindo uma comparação justa.

#### Função `filtrar_placa` (Regex)
* **Finalidade:** Seleciona apenas o trecho do texto reconhecido que se enquadra nos padrões de placas brasileiras.
* **Padrões Válidos:** Utiliza uma expressão regular (`re.compile`) que aceita os formatos:
    * **Placa Tradicional:** `^[A-Z]{3}\d{4}$` (Ex.: AAA1234)
    * **Placa Mercosul:** `^[A-Z]{3}\d[A-Z]\d{2}$` (Ex.: ABC1D23)
* **Fallback:** Se nenhum padrão for encontrado, tenta retornar o último texto reconhecido, que frequentemente é a placa. Caso contrário, retorna vazio.

### 3. Processamento, Cálculo e Métricas

* **Processamento de Imagem:** A imagem é processada pela `preprocessar_imagem` e enviada ao `reader.readtext()`.
* **Filtragem:** O resultado bruto do OCR (`resultado`) é filtrado pela `filtrar_placa()`.
* **Cálculo de Erros:** A **distância de Levenshtein** (`Levenshtein.distance`) é calculada entre o `textoCorretoLimpo` e o `textoReconhecidoLimpo`. Essa distância representa o número de caracteres incorretos (erros).
* **Métrica CER:** O CER individual de cada imagem é calculado pela fórmula:
    $$
    CER = \frac{\text{distância de Levenshtein}}{\text{comprimento do texto correto}}
    $$

## Resultado

O *script* itera sobre as imagens (limitado às 10 primeiras para testes), exibe o **CER individual**, o texto reconhecido (OCR) e o texto correto (GT) para cada placa.

Ao final, calcula-se o **Character Error Rate (CER) médio total**, que indica a taxa geral de erro do sistema OCR para o conjunto analisado, fornecendo um indicador quantitativo da performance.
