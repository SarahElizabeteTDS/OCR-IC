# Glossário Técnico

Este glossário reúne termos técnicos utilizados na pesquisa, servindo como referência rápida.

---

## A

* **API (Application Programming Interface):** Interface que pode ser:
    * **API Local (Biblioteca):** Conjunto de funções e métodos executados dentro do código, com processamento local (Exemplo: `TessBaseAPI`).
    * **API Web (HTTP/REST):** Interface acessada via rede, enviando dados para um servidor e recebendo a resposta processada (Exemplo: Google Vision API).
>  **Diferença principal:** APIs locais garantem independência de rede e privacidade; APIs web dependem de servidores externos e conexão estável.

---

## B

* **Binarização:** Técnica de pré-processamento de imagens que converte pixels para **preto e branco**, facilitando a detecção e segmentação de caracteres pelo OCR. Geralmente utilizada após a conversão para escala de cinza.

---

## C

* **CER (Character Error Rate):** A Taxa de Erro de Caracteres é uma métrica que mede o desempenho de modelos (ASR, OCR) calculando a porcentagem de caracteres transcritos incorretamente.
$$
CER = \frac{Substituições + Inserções + Deleções}{Número \ total \ de \ caracteres \ corretos}
$$
É calculada usando a **distância de Levenshtein**; quanto menor o valor, melhor a precisão.
* **CRNN (Convolutional Recurrent Neural Network):** Modelo híbrido que combina **Redes Convolucionais (CNNs)** e **Redes Recorrentes (RNNs)**, geralmente com CTC, usado para tarefas de OCR e reconhecimento sequencial de texto.
    * **CNN:** Extrai características visuais da imagem.
    * **RNN/LSTM:** Processa sequências, como caracteres ou palavras.
    * **CTC:** Permite treinar sem alinhamento explícito.

---

## D

* **Datasets:** Conjunto de dados organizados (tabelas, imagens, textos, áudios) utilizado para treinar, validar ou testar algoritmos de machine learning e processamento de dados.
* **Deep Learning (Aprendizado Profundo):** Área dentro do **Machine Learning** que utiliza **redes neurais profundas** (com muitas camadas). É essencial em tarefas como reconhecimento facial, tradução automática e geração de imagens/textos.

---

## G

* **GPU CUDA:** **CUDA (Compute Unified Device Architecture)** é uma plataforma da NVIDIA que permite a utilização das **GPUs (placas de vídeo)** para computação paralela de alta performance. Usada para acelerar significativamente o treinamento de redes neurais, processamento de imagens e cálculos pesados.

---

## L

* **Levenshtein (Algoritmo de):** Algoritmo que mede a **diferença** entre duas strings calculando o número mínimo de edições (inserção, exclusão ou substituição) necessárias para transformar uma na outra. Amplamente usado em correção automática, comparação de textos e detecção de plágio.

---

## M

* **Machine Learning (Aprendizado de Máquina):** Subárea da **Inteligência Artificial** que permite que sistemas **aprendam com dados** e melhorem seu desempenho com a experiência, sem precisar ser explicitamente programados.

---

## P

* **PP-OCR (PaddlePaddle OCR):** Solução de OCR baseada em **PaddlePaddle**, projetada para ser eficiente e leve. Inclui etapas de detecção, reconhecimento e pós-processamento, sendo adequada para dispositivos com recursos limitados.
* **Pré-Processamento de Imagem:** Conjunto de técnicas aplicadas em imagens antes do OCR para melhorar a qualidade e precisão do reconhecimento de texto. Inclui:
    * Escala de cinza
    * Binarização
    * Remoção de ruído
    * Correção de inclinação
    * Segmentação de linhas e caracteres

---

## R

* **Redes Neurais:** As **Redes Neurais Artificiais (RNA)** são modelos inspirados no cérebro humano, compostos por **neurônios artificiais** organizados em camadas. Utilizadas para reconhecer padrões complexos, realizar classificações e previsões.
* **Regex (Expressões Regulares):** Conjunto de padrões utilizados para busca e manipulação de strings. Permitem identificar, validar ou extrair trechos de texto seguindo regras específicas.
    * Exemplo: `\d+` → encontra uma ou mais ocorrências de dígitos numéricos.

---

## V

* **VENV:** **Virtual Environment** é um módulo nativo do **Python** que permite criar **ambientes virtuais isolados**. Usado para gerenciar versões de bibliotecas e dependências de projetos diferentes sem causar conflitos.
* **VLM (Vision Language Model):** Modelo multimodal capaz de interpretar **imagens e texto simultaneamente**, permitindo responder perguntas sobre imagens ou descrever conteúdos visuais. Pode auxiliar no OCR de documentos complexos.