# Introdução ao Reconhecimento Óptico de Caracteres (OCR)

## Problemática

O crescente volume de dados e documentos gerados diariamente exige **soluções eficazes para a digitalização e o processamento de textos**. A bolsa de Iniciação Tecnológica e Inovação (ITI) busca abordar essa necessidade.

Contudo, a implementação dessa tecnologia não é trivial. A escolha dos métodos e ferramentas apropriadas é desafiadora, dada a grande variedade de linguagens e bibliotecas dedicadas ao OCR.

> “De acordo com estimativas realizadas em 2014, de 2013 a 2020 o universo digital irá aumentar de 4,4 trilhões de gigabytes para 44 trilhões de gigabytes”
> *Turner, Gantz et al. 2014*

> “Escolher a tecnologia certa pode influenciar significativamente a precisão, a velocidade e a flexibilidade de um sistema OCR”
> *Goodfellow et al., 2016*

---

## Conceitos Fundamentais

### O que é Visão?

> “A visão é o processo de descobrir, a partir de imagens, o que está presente no mundo e onde está localizado.”
> *BATISTA NETO, João do E. S. Instituto de Ciências Matemáticas e de Computação – USP*

### O que é Visão Computacional?

> “É a ciência que desenvolve as bases teóricas e algorítmicas pelas quais informações úteis são automaticamente extraídas de imagens por meio de computadores.”
> *BATISTA NETO, João do E. S. Instituto de Ciências Matemáticas e de Computação – USP*

> “A Visão Computacional é o processo de modelagem e replicação da visão humana usando software e hardware.”
> *Data Science Academy*

---

## Um Típico Sistema de Visão Computacional

Um sistema de visão computacional opera em um pipeline estruturado para transformar dados brutos de imagem em informação significativa.

1.  **Aquisição:** Sensores captam a luz refletida do objeto e a transformam em um sinal digital (imagem).

2.  **Pré-processamento:** Etapa que visa melhorar a qualidade da imagem antes da análise:
    * **Escala de Cinza:** Converte a imagem colorida (RGB) em tons de cinza, mantendo apenas a intensidade da luz.
    * **Binarização:** Transforma a imagem em preto e branco com base em um limiar (threshold), destacando regiões de interesse (texto).
    * **Remoção de Ruído:** Aplica filtros (média, gaussiano, mediana) para suavizar variações indesejadas e melhorar a nitidez.
    * **Correção de Inclinação (Deskew):** Realinha o texto para corrigir inclinações, otimizando o reconhecimento.

3.  **Segmentação:** Ocorre após o pré-processamento. Divide a imagem em partes de interesse, como linhas, palavras ou caracteres, para que cada parte seja analisada individualmente.

4.  **Processamento:** Aplica operações matemáticas e morfológicas (como dilatação, erosão e normalização) para ajustar formas e tamanhos dos caracteres, tornando-os mais uniformes.

5.  **Análise e Extração:** Identifica formas e bordas, transformando regiões em vetores de características.

6.  **Reconhecimento (OCR/IA):** A rede neural interpreta os padrões e converte as características visuais em texto legível. Esta é a etapa final onde o **OCR** atua.

---

## Definição de OCR

**OCR (Reconhecimento Óptico de Caracteres)** é uma tecnologia que permite a conversão automática de texto presente em imagens (digitais, escaneadas ou fotografadas) em **texto editável e pesquisável**.

Essa tecnologia identifica caracteres (letras, números, símbolos) a partir dos pixels da imagem, interpretando-os para gerar uma versão textual. Softwares avançados preservam formatação, fonte e tamanho, facilitando a reutilização e acessibilidade dos documentos digitalizados. O funcionamento do OCR envolve o **reconhecimento de padrões**, detecção de características e, nos sistemas modernos, o uso de **Inteligência Artificial (IA) e Deep Learning***.

O OCR tradicional dependia de técnicas manuais. Com o avanço do *deep learning*, surgiram bibliotecas modernas que utilizam diversos tipos de *redes neurais* para reconhecer caracteres com mais precisão, mesmo em condições adversas. Essa evolução aproximou o OCR dos **Modelos de Visão-Linguagem (VLMs)**, unindo reconhecimento visual e compreensão contextual.

> “O reconhecimento ótico de caracteres (OCR) é uma tecnologia que usa extração automatizada de dados para converter rapidamente imagens de texto em um formato legível por máquina.”
> *IBM (International Business Machines Corporation)*

> “A aplicação do OCR é ampla, abrangendo áreas como digitalização de documentos históricos, automação de processos empresariais, análise de formulários e acessibilidade digital para pessoas com deficiências visuais”
> *Yang & Wang, 2016*

**Fontes:**
* [https://www.explainthatstuff.com/how-ocr-works.html](https://www.explainthatstuff.com/how-ocr-works.html)
* [https://techterms.com/definition/ocr](https://techterms.com/definition/ocr)
* [https://www.necc.mass.edu/wp-content/uploads/accessible-media-necc/uncategorized/resources/What-is-OCR.pdf](https://www.necc.mass.edu/wp-content/uploads/accessible-media-necc/uncategorized/resources/What-is-OCR.pdf)

---

## Objetivo da Pesquisa

Esta pesquisa visa **avaliar as tecnologias atuais de OCR** (incluindo linguagens e bibliotecas) para identificar aquelas que oferecem o **melhor desempenho e funcionalidade** em diferentes contextos. O objetivo é fornecer materiais para auxiliar na escolha e implementação das ferramentas mais adequadas a cada aplicação.

> “No contexto moderno as soluções de OCR são fundamentais para a eficiência e a produtividade em diversos setores, tornando a escolha das tecnologias apropriadas um aspecto crítico para o sucesso de qualquer projeto que envolva processamento de texto”
> *Tesseract OCR, 2024; Neumann & Minka, 2016*

---

## Pesquisa e Análise de Bibliotecas OCR

### Metodologia de Testes

Cada uma das bibliotecas selecionadas foi submetida a 4 tipos de testes, com o intuito de simular cenários variados, desde o uso básico até a aplicação em contextos reais de desempenho.

#### 1. Teste de Reconhecimento Óptico de Caracteres (Básico)
>Esse teste pode ser encontrado na pasta das bibliotecas como `TesteUm`
Verificar a capacidade inicial e simples da biblioteca de extrair textos em português de uma imagem (rótulo de garrafa de Sprite), sem qualquer pré-processamento. O script exibe o texto reconhecido e o valor de confiança para uma avaliação visual inicial do desempenho.

#### 2. Teste de Detecção e Visualização Gráfica
>Esse teste pode ser encontrado na pasta das bibliotecas como `TesteDois`
Realizar o reconhecimento e, adicionalmente, apresentar os resultados de forma visual, marcando as regiões de texto na imagem. O script utiliza OpenCV para desenhar caixas delimitadoras e o Matplotlib para a exibição, permitindo validar graficamente a localização e o conteúdo do texto.

#### 3. Teste em Cenário Dinâmico (Webcam)
>Esse teste pode ser encontrado na pasta das bibliotecas como `TesteTres`
Avaliar o desempenho em tempo real, utilizando a **webcam** para capturar *frames* contínuos. Apenas textos com confiança superior a **0.75** eram considerados. Este teste demonstrou como o OCR se comporta com variações de posição, iluminação e movimento, aproximando-o de aplicações práticas.

#### 4. Teste de Erros (Conjunto Fixo)
>Esse teste pode ser encontrado na pasta das bibliotecas como `TesteErrosLocal`
Aplicar OCR em um conjunto **fixo e manual** de imagens de placas, comparando o texto reconhecido com o texto correto (*ground truth*).
* **Métrica:** **Character Error Rate (CER)**, calculada pela **Distância de Levenshtein** (número de inserções, remoções ou substituições necessárias para transformar uma *string* na outra).
* **Normalização:** Uso de `limpar_texto` (remove caracteres especiais, padroniza maiúsculas) e `filtrar_placa` (usa **regex** para isolar padrões válidos como `AAA0000`).

#### 5. Teste Final com Dataset Padronizado
>Esse teste pode ser encontrado na pasta das bibliotecas como `TesteErrosDataset`
Avaliar o desempenho de EasyOCR, Tesseract e PaddleOCR em um **pipeline padronizado e automatizado**, utilizando um **dataset do Roboflow** (formato YOLO) com leitura via API Key.
* **Pré-processamento Crítico:** A função `preprocessar_imagem` (OpenCV) aplica escala de cinza e binarização de Otsu, mas **reconverte a imagem para RGB (3 canais)** no final. Esta reconversão é **essencial para o EasyOCR** (que utiliza redes CRNN) e garante que o modelo receba o formato de dados adequado.
* **Métrica:** O **CER médio total** é calculado com base na **Distância de Levenshtein** sobre o dataset completo, após a aplicação de limpeza e filtragem por regex.

---

## Estrutura do Projeto

A organização do repositório foi planejada para garantir **clareza, padronização e facilidade de navegação** entre os testes, bibliotecas e documentações.

| Diretório | Propósito |
| :--- | :--- |
| `ComparacaoOCR/` | Contém o documento `ComparacaoLocal.MD`, com a análise comparativa dos testes (precisão, eficiência e comportamento) das bibliotecas usando como base os testes realizados com o dataset LOCAL. E o documento `ComparacaoDataset.MD` que realiza essa mesma análise com os resultados obtidos nos testes com o dataset. | 
| `ImagensTestes/` | Contém as imagens de entrada utilizadas nos experimentos, divididas em subpastas padronizadas (`testesUm/`, `testesDois/`, etc.). |
| `TestesEASYOCR/` | Abriga os **experimentos e scripts específicos do EasyOCR**, com `README.md` detalhado em cada subpasta de teste. |
| `TestesPaddleOCR/` | Segue a mesma estrutura de testes do EasyOCR, mas dedicado ao **PaddleOCR**, incluindo documentação sobre instalação e uso. |
| `TestesTesseractOCR/` | Conjunto de testes voltados ao **Tesseract OCR**, com `README.md` que detalha as configurações e resultados. |
| `TestesMMOCR/` | Responsável pelos testes realizados com o **MMOCR**, incluindo documentação sobre dificuldades encontradas. |
| `GLOSSARIO.MD` | Arquivo de **consulta rápida** com os principais termos técnicos utilizados ao longo do projeto. |
| `README.md` (Principal) | O presente arquivo, que reúne a Introdução ao OCR e a visão geral do projeto. |

---

## Linguagens de Programação e Principais Bibliotecas

### ● Python

#### 1. EasyOCR
O EasyOCR surgiu em 2020 pela Jaided AI como um projeto *open source* com o objetivo de oferecer uma solução prática e de **fácil uso** para reconhecimento de texto. A biblioteca se destaca pela ampla compatibilidade com **mais de 80 idiomas** e por sua filosofia de reduzir a complexidade da integração de OCR em Python.

**Principais Recursos:**
* Programação baseada em **Deep Learning**, permitindo reconhecimento de padrões complexos.
* Suporte multilíngue.
* Aproveitamento de GPU via **CUDA**.

| Critério | Detalhe (Avaliação c/ dataset local) |
| :--- | :--- |
| % de erro | 7.14% |
| Tempo de resposta | 6.855s |
<br>

> **Nota:** Neste estágio inicial, foram utilizadas **10 amostras** do dataset próprio, com resultados preliminares.
<br> 

| Critério | Detalhe (Avaliação c/ dataset RoboFlow) |
| :--- | :--- |
| % de erro | 35.71% |
| Tempo de resposta | 1 min e 40s |
<br>

> **Nota:** Neste teste foram utilizadas apx. **730 amostras**.
<br>

| Critério | Detalhe |
| :--- | :--- |
| Facilidade de instalação da biblioteca | Varia, consultar o `read.me` do repositório `TestesEASYOCR`. |
| Facilidade de uso da biblioteca | **Alta:** API simples e intuitiva. |

**Fontes utilizadas:**
* [https://www.youtube.com/watch?v=QX0u69qqM3k](https://www.youtube.com/watch?v=QX0u69qqM3k)
* [https://medium.com/@adityamahajan.work/easyocr-a-comprehensive-guide-5ff1cb850168](https://medium.com/@adityamahajan.work/easyocr-a-comprehensive-guide-5ff1cb850168)
* [https://www.jaided.ai/easyocr/tutorial/](https://www.jaided.ai/easyocr/tutorial/)
* [https://github.com/JaidedAI/EasyOCR](https://github.com/JaidedAI/EasyOCR)
* [https://www.jaided.ai/easyocr/documentation/](https://www.jaided.ai/easyocr/documentation/)

---

#### 2. PaddleOCR
Desenvolvido dentro do ecossistema do **PaddlePaddle** (framework da Baidu), o PaddleOCR é uma solução completa para OCR. Ele oferece modelos de detecção e reconhecimento, além de ferramentas de anotação de dados e *deployment*. Suporta **mais de 80 idiomas** e possui modelos otimizados tanto para dispositivos com recursos limitados quanto para servidores robustos.

**Principais Recursos:**
* **Alta performance** com modelos otimizados para precisão e velocidade.
* Suporte multilíngue para mais de 80 idiomas.
* Compatível com **GPU CUDA**.
* Permite treinamento personalizado com *datasets* específicos.

| Critério | Detalhe (Avaliação c/ dataset local) |
| :--- | :--- |
| % de erro | 2.86% |
| Tempo de resposta | 20.26s |
<br>

> **Nota:** Neste estágio inicial, foram utilizadas **10 amostras** do dataset próprio, com resultados preliminares. 
<br>

| Critério | Detalhe (Avaliação c/ dataset RoboFlow) |
| :--- | :--- |
| % de erro | 32.11% |
| Tempo de resposta | 19 min e 29s |
<br>

> **Nota:** Neste teste foram utilizadas apx. **730 amostras**.

> PaddleOCR geralmente utiliza modelos de aprendizado profundo mais modernos e complexos (como combinações de modelos de detecção e reconhecimento de texto baseados em redes neurais), que são mais robustos e precisos em cenários variados, e portanto, mais demorados.

<br>

| Critério | Detalhe |
| :--- | :--- |
| Facilidade de instalação da biblioteca | Varia, consultar o `read.me` do repositório `TestesPaddleOCR`. |
| Facilidade de uso da biblioteca | **Alta:** API modular e bem documentada. |


**Fontes utilizadas:**
* [https://www.youtube.com/watch?v=kkgN3hzkSs4](https://www.youtube.com/watch?v=kkgN3hzkSs4)
* [https://www.youtube.com/watch?v=0OA9RdW2saE](https://www.youtube.com/watch?v=0OA9RdW2saE)
* [https://github.com/PaddlePaddle/PaddleOCR/blob/main/docs/quick_start.en.md](https://github.com/PaddlePaddle/PaddleOCR/blob/main/docs/quick_start.en.md)
* [https://mlhive.com/2023/04/optical-character-recognition-using-paddleocr-in-python](https://mlhive.com/2023/04/optical-character-recognition-using-paddleocr-in-python)
* [https://github.com/PaddlePaddle/PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR)
* [https://paddlepaddle.github.io/PaddleOCR/latest/en/index.html](https://paddlepaddle.github.io/PaddleOCR/latest/en/index.html)

---

#### 3. MMOCR
O MMOCR é parte do **OpenMMLab**, uma comunidade dedicada a soluções de visão computacional em **PyTorch**. Lançado em 2021, o projeto é um *toolbox* abrangente que cobre desde a detecção e o reconhecimento de texto até tarefas de nível mais alto, como extração de informações. Seu objetivo é ser uma base sólida para pesquisa e aplicações avançadas. 

**Dificuldades encontradas**
A biblioteca MMOCR apresentou barreiras de implementação significativas que comprometem sua viabilidade no projeto, tanto no Windows quanto no Linux. O esforço e o tempo necessários para depurar e estabilizar o ambiente MMOCR não se justificam em comparação com alternativas como EasyOCR e PaddleOCR, que oferecem funcionalidade semelhante com instalação substancialmente mais simples.

> Mais informações detalhadas sobre as dificuldades de instalação e os testes preliminares estão disponíveis no README.md do diretório TestesMMOCR.

**Fontes utilizadas:**
* [https://colab.research.google.com/github/open-mmlab/mmocr/blob/dev-1.x/demo/tutorial.ipynb](https://colab.research.google.com/github/open-mmlab/mmocr/blob/dev-1.x/demo/tutorial.ipynb)
* [https://www.ikomia.ai/blog/easy-text-extraction-using-mmocr](https://www.ikomia.ai/blog/easy-text-extraction-using-mmocr)
* [https://github.com/open-mmlab/mmocr](https://github.com/open-mmlab/mmocr)
* [https://mmocr.readthedocs.io/en/latest/](https://mmocr.readthedocs.io/en/latest/)

---

### ● C++

#### 1. Tesseract OCR
O Tesseract é um dos motores de OCR mais antigos e influentes, desenvolvido originalmente pela Hewlett-Packard (HP) e patrocinado pela **Google** desde 2006. A versão 4 (2018) incorporou **Redes Neurais Recorrentes baseadas em LSTM** (*Long Short-Term Memory*), aumentando significativamente a precisão. A versão 5 (2021) o consolidou como uma das principais ferramentas *open source*.

**Principais Recursos:**
* Alta precisão, especialmente para texto impresso.
* Modularidade para ajustes específicos.
* Permite treinamento com *datasets* personalizados.

| Critério | Detalhe (Avaliação c/ dataset local) |
| :--- | :--- |
| % de erro | 44.2% |
| Tempo de resposta | 2.15s |
<br>

> **Nota:** Neste estágio inicial, foram utilizadas **10 amostras** do dataset próprio, com resultados preliminares. 
<br>

| Critério | Detalhe (Avaliação c/ dataset RoboFlow) |
| :--- | :--- |
| % de erro | 122.354% |
| Tempo de resposta | 2 min e 11s |
<br>

> Tesseract muitas vezes exige um pré-processamento manual e cuidadoso da imagem (ex: ajuste de contraste, rotação) para atingir sua melhor precisão.

> **Nota:** Neste teste foram utilizadas apx. **730 amostras**.
<br> 

| Critério | Detalhe |
| :--- | :--- |
| Facilidade de instalação da biblioteca | Varia, consultar o `read.me` do repositório `TestesTesseractOCR`. |
| Facilidade de uso da biblioteca | **Média:** Requer configuração de idioma e uso via linha de comando. |

**Fontes utilizadas:**
* [https://tesseract-ocr.github.io/tessdoc/Examples_C++.html](https://tesseract-ocr.github.io/tessdoc/Examples_C++.html)
* [https://medium.com/building-a-simple-text-correction-tool/basic-ocr-with-tesseract-and-opencv-34fae6ab3400](https://medium.com/building-a-simple-text-correction-tool/basic-ocr-with-tesseract-and-opencv-34fae6ab3400)
* [https://github.com/tesseract-ocr/tesseract](https://github.com/tesseract-ocr/tesseract)
* [https://tesseract-ocr.github.io/tessdoc/](https://tesseract-ocr.github.io/tessdoc/)

---

## Arquivos Complementares de Pesquisa

1.  **Pesquisa Bibliográfica Inicial:** Introdução ao OCR, conceitos básicos, funcionamento e aplicações (público-alvo: iniciantes).
2.  **Técnicas de Pré-Processamento de Imagem:** Estudo sobre como máquinas recebem e processam imagens, focando no pré-processamento para OCR.
3.  **Estudo Complementar sobre VLM (Vision Language Model):** Introdução aos VLMs, funcionamento, capacidades multimodais e possíveis aplicações em extração de texto de imagens complexas.

| Documento | Link de Acesso |
| :--- | :--- |
| Pesquisa Bibliográfica Inicial | [https://docs.google.com/document/d/14gJJq-nro0M_h0czu-KwkuZMaMaLCmpZa_R5KOETiXg/edit?usp=sharing](https://docs.google.com/document/d/14gJJq-nro0M_h0czu-KwkuZMaMaLCmpZa_R5KOETiXg/edit?usp=sharing) |
| Técnicas de Pré-Processamento de Imagem | [https://docs.google.com/document/d/1puToYPYpuHUt45IZKSFABLvwfBgswcEg14MK90Ttnbs/edit?usp=sharing](https://docs.google.com/document/d/1puToYPYpuHUt45IZKSFABLvwfBgswcEg14MK90Ttnbs/edit?usp=sharing) |
| Estudo Complementar sobre VLM | [https://docs.google.com/document/d/1bGGXjY59TzhtVGawkSeW9emQPinhxsHYMb8IbxKldqw/edit?usp=sharing](https://docs.google.com/document/d/1bGGXjY59TzhtVGawkSeW9emQPinhxsHYMb8IbxKldqw/edit?usp=sharing) |