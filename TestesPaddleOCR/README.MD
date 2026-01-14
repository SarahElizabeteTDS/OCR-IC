### Manual de Instalação do PaddleOCR

Este documento descreve o processo completo de instalação e configuração
do **PaddleOCR** nos sistemas operacionais **Windows 10** e **Ubuntu 20.04+**, além de apresentar instruções para execução, dependências necessárias e contextualização técnica sobre a biblioteca.

## Sumário

-   [1. Sobre o PaddleOCR](#1-sobre-o-paddleocr)
-   [2. Pré-requisitos](#2-pré-requisitos)
-   [3. Instalação no Windows 10](#3-instalação-no-windows-10)
-   [4. Instalação no Ubuntu 20.04+](#4-instalação-no-ubuntu-2004)
-   [5. Testando a instalação](#5-testando-a-instalação)
-   [6. Entendendo o contexto do Python e OCR](#6-entendendo-o-contexto-do-python-e-ocr)
-   [7. Referências](#7-referências)

------------------------------------------------------------------------

## 1. Sobre o PaddleOCR

O **PaddleOCR** é uma biblioteca de *reconhecimento óptico de caracteres (OCR)* desenvolvida pela **Baidu**, baseada no framework de*Deep Learning* **PaddlePaddle**. Ela oferece modelos de reconhecimento de texto de ponta e suporte para mais de **80 idiomas** incluindo português, inglês e chinês.
A biblioteca é amplamente utilizada em aplicações que demandam **alta precisão e velocidade** em tarefas de OCR, como digitalização de documentos, placas, e textos em ambientes complexos.
O PaddleOCR possui uma estrutura modular com modelos separados para **detecção** e **reconhecimento de texto**, permitindo ajustes finos de desempenho e customização de pipelines.

------------------------------------------------------------------------

## 2. Pré-requisitos

Antes de instalar o PaddleOCR, verifique se possui:

-   Python 3.8+ instalado.
-   pip (gerenciador de pacotes do Python) atualizado.
-   Um ambiente de desenvolvimento (como o Visual Studio Code).
-   virtualenv ou outro sistema de isolamento de ambiente.
-   OpenCV (opcional, mas útil para manipulação de imagens).

------------------------------------------------------------------------

## 3. Instalação no Windows 10

1.  **Verifique se o Python está instalado:**

    ``` bash
    python --version
    ```

2.  **Verifique se o pip está instalado:**

    ``` bash
    pip --version
    ```

3.  **Crie um ambiente virtual:**

    ``` bash
    python -m venv venv
    ```

4.  **Ative o ambiente virtual:**

    ``` bash
    venv\Scripts\activate
    ```

5.  **Instale as bibliotecas necessárias:**

    ``` bash
    pip install paddleocr
    pip install paddlepaddle -f https://paddlepaddle.org.cn/whl/simple
    ```

6.  **Navegue até a pasta do projeto:**

    ``` bash
    cd Caminho\para\a\pasta\do\projeto
    ```

7.  **Execute o script Python:**

    ``` bash
    python nomeDoProjeto.py
    ```

------------------------------------------------------------------------

## 4. Instalação no Ubuntu 20.04+

1.  **Verifique se o Python está instalado:**

    ``` bash
    python3 --version
    ```

2.  **Verifique se o pip está instalado:**

    ``` bash
    pip3 --version
    ```

3.  **Atualize os pacotes:**

    ``` bash
    sudo apt update
    ```

4.  **Instale o módulo de ambiente virtual:**

    ``` bash
    sudo apt install python3-venv
    ```

5.  **Crie o ambiente virtual:**

    ``` bash
    python3 -m venv venv
    ```

6.  **Ative o ambiente virtual:**

    ``` bash
    source venv/bin/activate
    ```

7.  **Instale as bibliotecas necessárias:**

    ``` bash
    pip install paddleocr
    pip install paddlepaddle -f https://paddlepaddle.org.cn/whl/simple
    ```

8.  **Acesse a pasta do projeto:**

    ``` bash
    cd /caminho/para/o/projeto
    ```

9.  **Execute o script Python:**

    ``` bash
    python nomeDoProjeto.py
    ```

10. **Para sair do ambiente virtual:**

``` bash
deactivate
```

------------------------------------------------------------------------

## 5. Testando a instalação

Exemplo simples de leitura de texto com uma imagem local:

``` python
from paddleocr import PaddleOCR

# Cria o objeto OCR
ocr = PaddleOCR(use_angle_cls=True, lang='pt')

# Executa a leitura em uma imagem
result = ocr.ocr('placa_teste.jpg', cls=True)

# Exibe os resultados
for line in result[0]:
    print(f"Texto: {line[1][0]} | Confiança: {line[1][1]:.2f}")
```

Se o PaddleOCR estiver instalado corretamente, ele exibirá o texto reconhecido e o nível de confiança do modelo.

------------------------------------------------------------------------

## 6. Entendendo o contexto do Python e OCR

O **PaddleOCR** utiliza uma arquitetura baseada em **detecção + reconhecimento**, o que o torna mais flexível e eficiente em imagens complexas.

A arquitetura típica envolve:

-   **DBNet (Differentiable Binarization Network):** detecta regiões com
    texto;
-   **CRNN (Convolutional Recurrent Neural Network):** reconhece o texto
    dentro das regiões detectadas;
-   **CLS (Angle Classifier):** ajusta a orientação do texto antes do
    reconhecimento.

Essa combinação permite ao PaddleOCR lidar com **textos inclinados, curvados e com diferentes fontes**, mantendo alta precisão.

------------------------------------------------------------------------

## 7. Referências

-   [Repositório oficial do PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR)
-   [Documentação do PaddlePaddle](https://www.paddlepaddle.org.cn/documentation/docs/en/guides/index_en.html)
-   [Artigo DBNet: Real-time Scene Text Detection](https://arxiv.org/abs/1911.08947)
-   [GitHub do Artigo](https://github.com/MhLiao/DB)
-   [Documentação BÁSICA que inclui CNN/CRNN](https://docs.google.com/document/d/1bGGXjY59TzhtVGawkSeW9emQPinhxsHYMb8IbxKldqw/edit?usp=sharing)