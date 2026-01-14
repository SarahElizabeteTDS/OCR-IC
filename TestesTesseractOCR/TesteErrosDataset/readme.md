# Relatório do Código de OCR com Tesseract + Dataset do Roboflow 

## Objetivo

Este código realiza **OCR (Reconhecimento Óptico de Caracteres)** em imagens de **placas de veículos** utilizando o **Tesseract**.  
Diferente das abordagens em Python, ele trabalha **offline**, sem solicitar chave de API do Roboflow, e calcula automaticamente o **CER (Character Error Rate)** comparando o texto reconhecido com o texto esperado.

---

## Como o Código Funciona com o Dataset do Roboflow

### Por que *não usa chave de API*?

O Roboflow **não possui SDK oficial para C++**, portanto não existe forma nativa de:

- baixar datasets  
- autenticar usuários  
- fazer requisições via API  
- ou acessar o Roboflow diretamente do C++  

**Solução adotada:**  
O dataset é baixado **uma única vez pelo Python**, usando o SDK oficial, e o código C++ trabalha **somente com os arquivos locais**.

---
## Bibliotecas Utilizadas

- **Tesseract** → OCR principal  
- **Leptonica** → Manipulação de imagens  
- **regex** → Identificação do padrão da placa  
- **filesystem** → Leitura automática das imagens no dataset  
- **string**, **map**, **vector**, **algorithm**, **cctype** → Utilidades gerais do C++  

---

## Função `limparTexto`

Responsável por padronizar o texto:

- remove caracteres que não são números ou letras  
- converte tudo para maiúsculas  

Isso garante comparações justas entre OCR e ground truth.

---

## Função `levenshtein`

Calcula a **distância de Levenshtein**, que mede:

- quantas alterações mínimas (inserção, remoção, substituição)  
- são necessárias para transformar uma string na outra  

Usado para calcular o **CER**.

---

## Função `filtrarPlaca`

Aplica expressão regular para encontrar o padrão de placa: *AAA0000*, se o OCR retornar textos extras (cidade, ruído etc.), o filtro:
- tenta localizar uma placa válida  
- retorna o último texto caso nenhuma seja encontrada  
- limpa caracteres errados  

---

## Extração da Placa Correta pelo Nome do Arquivo

O nome do arquivo: *AYO9034_png.rf.7812.png*    
É automaticamente transformado em: *AYO9034*

Sem precisar de:
- labels YOLO  
- arquivos .xml  
- JSON  
- API  

---
## Por Que Este Código é Diferente do Python?

### Python (EasyOCR + Roboflow SDK)

- baixa dataset automaticamente  
- usa API key  
- tem modelos YOLO para localizar a placa  
- faz pré-processamento avançado  
- EasyOCR já é otimizado para fontes impressas  

### C++ (Tesseract + Dataset Offline)

- não usa API key  
- não baixa nada da internet  
- processa só arquivos locais  
- extrai placa pelo nome do arquivo  
- depende do pré-processamento manual  
- Tesseract é mais sensível a ruídos  

---

## Conclusão

O código C++ é excelente para:

✔ testes offline  
✔ análises comparativas  
✔ benchmark puro do Tesseract  
✔ medição real de CER  
✔ controle total da pipeline  

Mas não possui:

- modelos de detecção embarcados  
- API do Roboflow  
- pré-processamento avançado  
- OCR robusto como o EasyOCR  
