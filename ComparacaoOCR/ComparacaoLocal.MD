# Comparação EasyOCR vs PaddleOCR vs Tesseract

## Dataset
- 10 imagens de placas veiculares no padrão **AAA1234**.
- OS CÓDIGOS UTILIZADOS PODEM SER ENCONTRADOS EM ../Testes(nomeBilioteca)/TesteErrosLocal
- Fonte: `/ImagensTestes/testesErros`.

## Métrica
- **CER (Character Error Rate)**: taxa de erro caractere a caractere, calculada pela distância de Levenshtein.
- Fórmula simplificada:  
  \[
  CER = \frac{nº\_de\_erros}{nº\_total\_de\_caracteres}
  \]

## Resultados por Imagem

| Imagem   | Esperado | EasyOCR  | CER EasyOCR | PaddleOCR | CER PaddleOCR | Tesseract | CER Tesseract |
|----------|----------|----------|-------------|-----------|---------------|-----------|---------------|
| img1.png | AYO9034  | YO9034   | 14.29%      | AYO9034   | 0.00%         | AYO9034P  | 14.29%        |
| img2.png | AZJ6991  | AZJ699   | 14.29%      | AZJ6991   | 0.00%         |           | 100%          |
| img3.png | FBZ9581  | FBZ958   | 14.29%      | FBZ958L   | 14.29%        |           | 100%          |
| img4.png | HPM9362  | HPM9362  | 0.00%       | HPM9362   | 0.00%         | HPM9362   | 0.00%         |
| img5.png | JGZ3298  | JGZ3298  | 0.00%       | JGZ3298   | 0.00%         | JGZ3298   | 0.00%         |
| img6.png | JOG9221  | JOG9221  | 0.00%       | JOG922    | 14.29%        | J0G922    | 28.57%        |
| img7.png | JPQ9870  | JPO9870  | 14.29%      | JPQ9870   | 0.00%         | PA9870    | 28.57%        |
| img8.png | JQV5526  | JQV5526  | 0.00%       | JQV5526   | 0.00%         |           | 100%          |
| img9.png | JRD2238  | JRD2238  | 0.00%       | JRD2238   | 0.00%         | INI2335   | 71.43%        |
| img10.png| JSK5419  | JSK549   | 14.29%      | JSK5419   | 0.00%         | JSK5419   | 0.00%         |

## Médias
- **EasyOCR CER médio**: **7.14%**
- **PaddleOCR CER médio**: **2.86%**
- **Tesseract CER médio**: **44.29%**

## Tempo de Execução
- **EasyOCR**: **6.855 segundos**
- **PaddleOCR**: **20.26 segundos**
- **Tesseract**: **2.15 segundos**
- Todos os testes foram realizados utilizando **CPU**.

## Metodologia dos Experimentos
1. As imagens foram processadas individualmente pelas três bibliotecas.
2. O texto reconhecido foi filtrado e normalizado:
    - Remoção de caracteres especiais e espaços usando **regex**.
    - Padronização para letras maiúsculas.
    - Aplicação de um padrão **regex `^[A-Z]{3}\d{4}$`** para selecionar sequências no formato de placas.
    - Caso o padrão não fosse encontrado, o último texto reconhecido era usado.
3. A métrica **CER** foi calculada utilizando a **distância de Levenshtein**, comparando cada resultado com a placa correta esperada.
4. Os resultados individuais foram somados e normalizados pelo total de caracteres para obter o **CER médio**.

## Conclusão
- O **EasyOCR** apresentou desempenho consistente em algumas imagens, mas cometeu erros em casos de omissão ou substituição de caracteres (por exemplo, confundindo “Q” com “O” ou omitindo o primeiro caractere).
- O **PaddleOCR** teve desempenho superior na média, alcançando **menos da metade do erro do EasyOCR**. Ele foi mais robusto na maioria dos casos, especialmente em imagens bem definidas.
- O **Tesseract** foi o mais rápido, mas apresentou **maior taxa de erro**, principalmente em imagens onde os caracteres estavam pouco nítidos ou parcialmente ausentes. Alguns casos tiveram **CER de 100%**, mostrando sensibilidade a imagens com ruído ou baixo contraste.
- **Análise comparativa**:
    - **EasyOCR**: melhor em imagens de placas com caracteres bem centralizados e contraste forte.
    - **PaddleOCR**: melhor robustez geral, com maior precisão em cenários variados.
    - **Tesseract**: extremamente rápido, mas menos confiável neste dataset, com falhas críticas em várias imagens.

Em resumo, para este dataset específico:
- **Melhor acurácia**: PaddleOCR
- **Melhor velocidade**: Tesseract
- **Compromisso entre precisão e robustez**: EasyOCR

---

Observando os resultados do dataset de placas veiculares, percebe-se uma diferença brusca de desempenho entre as três bibliotecas. A seguir, explicamos os principais fatores que contribuem para essas diferenças.

---

## 1. Pré-processamento de Imagem
- **EasyOCR e PaddleOCR**:
    - Aplicam ajustes automáticos de contraste, binarização e detecção de linhas/textos.
    - Esses ajustes ajudam a destacar os caracteres mesmo com pequenas imperfeições na imagem.
- **Tesseract**:
    - Não há pré-processamento no código atual (ex.: conversão para escala de cinza, binarização ou remoção de ruído).
    - Sensível a ruído, iluminação irregular ou fundos complexos, gerando CERs elevados em imagens não ideais.

---

## 2. Extração de Textos Múltiplos vs Único
- **EasyOCR**:
    - Retorna uma lista de blocos de texto detectados (`reader.readtext()`), permitindo filtrar pelo melhor candidato usando regex.
- **PaddleOCR**:
    - Retorna uma lista de linhas detectadas (`resultado[0]['rec_texts']`) e permite filtrar pelo padrão de placa.
- **Tesseract**:
    - Retorna todo o texto da imagem como uma única string.
    - Se a placa estiver parcialmente obscurecida ou com caracteres confusos, não há alternativas, aumentando o CER.

---

## 3. Modelos de OCR
- **EasyOCR**:
    - Utiliza CNN (Rede Neural Convolucional) + RNN (Rede Neural Recorrente) + CTC (Classificação Temporal Conectiva), treinado em múltiplos idiomas.
    - Relativamente robusto a pequenas deformações de caracteres.
- **PaddleOCR**:
    - Usa modelos CRNN (Rede Neural Convolucional Recorrente) ou PP-OCR (OCR da biblioteca PaddlePaddle), treinados para textos variados, incluindo placas.
    - Explica o CER médio menor (2.86%) mesmo em imagens desafiadoras.
- **Tesseract**:
    - Baseado em LSTM (Memória de Longo e Curto Prazo), treinado para documentos, não placas.
    - Confunde caracteres visualmente semelhantes (ex.: “0” vs “O”, “1” vs “I”).

---

## 4. Regex e Filtragem de Placas
- Todos os códigos utilizam regex `^[A-Z]{3}\d{4}$`.
- **Problema com Tesseract**:
    - Se não houver nenhum candidato que bata com o regex, utiliza-se `lista.back()` (frequentemente vazio ou incorreto).
    - Isso gera CERs de 100% em várias imagens.

---

## 5. Velocidade vs Precisão
| OCR        | Tempo de Execução | Observação |
|------------|-----------------|------------|
| Tesseract  | 2.15 s           | Muito rápido, mas menos preciso |
| EasyOCR    | 6.85 s           | Equilíbrio entre velocidade e precisão |
| PaddleOCR  | 20.26 s          | Mais lento, mas altamente robusto e preciso |

---

## 6. Principais Causas da Diferença Brusca
1. **Falta de pré-processamento no Tesseract** → imagens com ruído ou baixo contraste prejudicam a acurácia.
2. **Modelo treinado para documentos, não placas** → confusão entre caracteres similares.
3. **Extração de múltiplos candidatos vs único** → EasyOCR e PaddleOCR têm chance de pegar o texto correto; Tesseract não.
4. **Sensibilidade a fundo e iluminação** → EasyOCR e PaddleOCR usam pipelines modernos de detecção de texto; Tesseract depende apenas do LSTM.

---

## Conclusão
- **Tesseract**:
    - Rápido, mas altamente sensível a condições visuais.
    - CER médio alto (44%) reflete vulnerabilidade a imagens com ruído ou baixo contraste.
- **EasyOCR**:
    - Bom equilíbrio entre velocidade e precisão.
    - CER médio moderado (7.14%), robusto a pequenos ruídos.
- **PaddleOCR**:
    - Mais lento, mas robusto e preciso para placas em condições variadas.
    - CER médio baixo (2.86%).

**Resumo**:
- **Melhor acurácia**: PaddleOCR
- **Melhor velocidade**: Tesseract
- **Compromisso entre precisão e robustez**: EasyOCR

> Em outras palavras, Tesseract falha em cenários visuais desafiadores, enquanto EasyOCR e PaddleOCR possuem pipelines modernos que aumentam a acurácia, especialmente em imagens de placas.

*ADENDO: ESTE RESULTADO É PRELIMINAR E UTILIZA UM DATASET MUITO PEQUENO, PARA RESULTADOS MAIS CONFIAVEIS, CONSULTAR "ComparacaoDataset.MD"*