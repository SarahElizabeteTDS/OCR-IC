# Relatório do Código de OCR com Tesseract e Cálculo de CER

## Objetivo

O código tem como objetivo realizar o reconhecimento óptico de caracteres (OCR) em imagens contendo **placas de veículos**, utilizando a biblioteca **Tesseract**.  
Após o reconhecimento, o texto extraído é comparado com o texto esperado, e é calculado o **Character Error Rate (CER)** — uma métrica que mede a taxa de erro caractere a caractere entre o texto reconhecido e o texto correto.

---

## Funcionamento do Código

### Bibliotecas Utilizadas

- **Tesseract**: biblioteca de OCR usada para extrair texto de imagens.
- **Leptonica**: utilizada pelo Tesseract para manipulação de imagens (`Pix*`).
- **regex**: para aplicar expressões regulares e filtrar o padrão de placas.
- **map**, **filesystem**, **string**, **algorithm**, **cctype**: bibliotecas padrão C++ para manipulação de strings, estruturas de dados e caracteres.

---

### Função `limparTexto`

- Remove todos os caracteres que **não são letras ou números**.
- Converte todos os caracteres para **maiúsculas**.
- Essa padronização garante comparações mais justas entre o texto reconhecido e o esperado.

---

### Função `levenshtein`

- Implementa o **algoritmo de distância de Levenshtein**, que mede a diferença entre duas strings.
- Calcula o número mínimo de operações (inserções, deleções ou substituições) necessárias para transformar uma string na outra.
- Essa distância é usada no cálculo do **CER (Character Error Rate)**.

---

### Função `filtrarPlaca`

- Utiliza **expressões regulares** para identificar padrões de placas brasileiras no formato `AAA0000`.
- Percorre os textos reconhecidos e verifica se algum deles corresponde ao padrão de placa.
- Caso não encontre nenhuma correspondência, retorna o **último texto reconhecido limpo**, o que pode capturar casos em que o OCR reconhece o nome da cidade junto da placa.
- Se nenhum texto válido for encontrado, retorna vazio.

---

### Processamento das Imagens

- Define o caminho base das imagens.

- Inicializa o Tesseract com o idioma inglês (eng).

- Para cada imagem no map, o programa:

  - Lê a imagem com pixRead.

  - Passa a imagem para o Tesseract com SetImage.

  - Obtém o texto reconhecido com GetUTF8Text.

  - Aplica filtrarPlaca para tentar extrair o formato de placa.

  - Limpa tanto o texto reconhecido quanto o texto esperado com limparTexto.

  - Calcula a distância de Levenshtein e o CER individual.
  
---

### Resultados e Observações

- O código conseguiu extrair placas em formato válido na maioria dos casos.

- O filtro por expressão regular ajudou a eliminar ruídos, como textos de cidades e letras soltas.

- Mesmo assim, algumas imagens ainda retornam vazias ou com erros de leitura, principalmente devido à:

  - Iluminação irregular.

  - Posição inclinada da placa.

  - Fontes diferentes ou baixa nitidez.

---

### Erros Identificados

Apesar do código conseguir extrair placas em formato válido na maioria dos casos, ainda foram observados diversos erros no reconhecimento do texto. Alguns textos retornam parcialmente corretos ou completamente vazios, principalmente em imagens com iluminação irregular, sombras ou reflexos sobre a placa. A posição inclinada da placa em relação à câmera, fontes diferentes e baixa nitidez dificultam a segmentação correta dos caracteres pelo Tesseract. Além disso, em alguns casos, o OCR captura textos adicionais, como o nome da cidade ou outras inscrições próximas à placa, o que interfere na filtragem correta. A ausência de pré-processamento, como binarização e ajuste de contraste, contribui para que o algoritmo tenha dificuldade em separar o texto do fundo, resultando em CERs mais altos em comparação com métodos mais robustos, como o EasyOCR, que aplicam internamente várias técnicas de melhoria de imagem.