### Manual de Instalaçãodo EasyOCR

Este documento descreve o processo completo de instalação e configuração do **EasyOCR** nos sistemas operacionais **Windows 10** e **Ubuntu 20.04+**, bem como fornece uma introdução sobre Python, ambientes virtuais etc.

## Sumário

- [1. Sobre o EasyOCR](#1-sobre-o-easyocr)
- [2. Pré-requisitos](#2-pré-requisitos)
- [3. Instalação no Windows 10](#3-instalação-no-windows-10)
- [4. Instalação no Ubuntu 20.04+](#4-instalação-no-ubuntu-2004)
- [5. Testando a instalação](#5-testando-a-instalação)
- [6. Entendendo o contexto do Python e OCR](#6-entendendo-o-contexto-do-python-e-ocr)
- [8. Referências](#8-referências)


## 1. Sobre o EasyOCR

O EasyOCR é uma biblioteca de *reconhecimento óptico de caracteres (OCR)*
desenvolvida em *Python*, baseada em redes neurais profundas (Deep
Learning). Criado pela empresa Jaided AI, o **EasyOCR** é capaz de
reconhecer texto em mais de 80 idiomas e oferece suporte a modelos de
rede neural pré-treinados, o que o torna extremamente eficaz para uso
imediato sem necessidade de treinamento adicional.

O funcionamento do EasyOCR é local, ele não depende de APIs externas
ou conexão com a internet após a instalação dos pacotes e modelos.

## 2. Pré-requisitos

Antes de instalar o EasyOCR, verifique se possui:

-   Python 3.8+ instalado
-   pip (gerenciador de pacotes do Python) atualizado
-   Um ambiente de desenvolvimento tal qual o visual studio code
-   virtualenv ou outro sistema de isolamento de ambiente
-   OpenCV (opcional, mas útil para pré-processamento de imagem)

## 3. Instalação no Windows 10

**Instalar o Python:**

1.  Baixe o instalador em
    [python.org/downloads](https://www.python.org/downloads/)
2.  Durante a instalação, marque a opção "Add Python to PATH".
3.  Teste no terminal:

``` bash
python --version
```

**Criar um ambiente virtual (recomendado):**

``` bash
python -m venv venv
venv\Scripts\activate
```

**Instalar o EasyOCR:**

``` bash
pip install easyocr
```

**Instalar dependências opcionais (recomendado):**

``` bash
pip install opencv-python-headless matplotlib
```

**Testar a instalação:**

``` bash
python -m easyocr
```

## 4. Instalação no Ubuntu 20.04+

**Atualizar o sistema:**

``` bash
sudo apt update && sudo apt upgrade -y
```

**Instalar o Python e dependências:**

``` bash
sudo apt install -y python3 python3-pip python3-venv
```

**Criar e ativar ambiente virtual:**

``` bash
python3 -m venv venv
source venv/bin/activate
```

**Instalar o EasyOCR:**

``` bash
pip install easyocr
```

**Testar a instalação:**

``` bash
python -m easyocr
```

## 5. Testando a instalação

Exemplo de teste simples com uma imagem local:

``` python
import easyocr

# Cria o leitor especificando o idioma
reader = easyocr.Reader(['pt', 'en'])

# Lê o texto da imagem
results = reader.readtext('placa_teste.jpg')

# Exibe resultados
for (bbox, text, prob) in results:
    print(f"Texto: {text} | Confiança: {prob:.2f}")
```

Se o EasyOCR estiver funcionando corretamente, ele exibirá o texto
detectado e o nível de confiança do modelo.

## 6. Entendendo o contexto do Python e OCR

O Python é uma linguagem de programação de alto nível, interpretada e de
tipagem dinâmica, amplamente utilizada em inteligência artificial,
análise de dados e visão computacional.

O EasyOCR utiliza uma arquitetura **CRNN (Convolutional Recurrent Neural
Network)**, que combina três elementos principais:

-   **CNN (Convolutional Neural Network):** extrai características
    visuais da imagem;
-   **RNN (Recurrent Neural Network):** interpreta a sequência dos
    caracteres;
-   **CTC (Connectionist Temporal Classification):** calcula a
    correspondência entre o texto previsto e o texto real.

Essa combinação permite que o modelo reconheça caracteres em textos de
tamanhos e formatos variados, mesmo em imagens com ruído, distorções ou
iluminação irregular.


## 7. Referências

-   [Página oficial do EasyOCR](https://github.com/JaidedAI/EasyOCR)
-   [Documentação Python](https://docs.python.org/3/)
-   [Documentação BÁSICA que inclui CNN/CRNN](https://docs.google.com/document/d/1bGGXjY59TzhtVGawkSeW9emQPinhxsHYMb8IbxKldqw/edit?usp=sharing)
