# Relatório do Código de OCR com PaddleOCR e Cálculo de CER

## Objetivo

O código tem como objetivo realizar o reconhecimento óptico de caracteres (OCR) em um conjunto de imagens contendo placas de veículos, utilizando o **PaddleOCR**. Em seguida, compara o texto reconhecido com o texto esperado e calcula o **Character Error Rate (CER)**, que mede a taxa de erro caractere a caractere entre o texto esperado e o reconhecido.

---

## Funcionamento do Código

### Importação de Bibliotecas

- **PaddleOCR**: biblioteca para reconhecimento óptico de caracteres desenvolvida pela PaddlePaddle.
- **Levenshtein**: calcula a distância de Levenshtein, ou seja, o número mínimo de inserções, substituições ou exclusões necessárias para transformar uma string em outra. *É necessária a instalação da biblioteca: pip install levenshtein*
- **os** e **re**: manipulam arquivos e realizam limpeza de texto via expressões regulares.

### Função `limpar_texto`

- Remove tudo que não for letras ou números usando expressão regular.
- Converte para letras maiúsculas e remove espaços extras.
- Padroniza a comparação entre os textos reconhecidos e esperados.

### Função `filtrar_placa`

- Define um **padrão de placa brasileira** no formato `AAA0000` usando regex.
- Percorre a lista de textos detectados pelo OCR:
  - Se encontrar algo no formato de placa, retorna imediatamente.
  - Caso não encontre, retorna o último texto lido (muitas vezes corresponde à placa acompanhada do nome da cidade).
  - Se a lista estiver vazia, retorna string vazia.

### Dados de Entrada

- Um dicionário `textosCorretos` mapeia o nome de cada imagem para o texto correto da placa.
- As imagens ficam na pasta `../../ImagensTestes/testesErros`.

### Processamento

1. O PaddleOCR é inicializado com `use_textline_orientation=True` e idioma português.
2. Para cada imagem:
   - O método `ocr.predict()` retorna uma lista com textos detectados, coordenadas e scores.
   - Extrai-se apenas a lista `rec_texts` (textos reconhecidos) de cada página retornada.
   - A função `filtrar_placa` seleciona o texto mais provável da placa.
3. Limpa-se o texto reconhecido e o esperado usando `limpar_texto`.
4. Calcula-se a distância de Levenshtein e o **CER** individual:
   \[
   CER = \frac{\text{distância}}{\text{tamanho do texto correto}}
   \]
5. Imprime-se o resultado para cada imagem:
   - CER individual.
   - Texto reconhecido.
   - Texto esperado.

---

## Resultado

- Ao final, o **CER médio** é calculado somando todos os erros e dividindo pelo total de caracteres analisados.
- Esse valor representa a taxa geral de erro do OCR para o conjunto de imagens.

