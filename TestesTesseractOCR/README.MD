# Manual de Instalação Tesseract OCR

Este documento descreve o processo completo de instalação e configuração do **Tesseract OCR** nos sistemas operacionais **Windows 10** e **Ubuntu 20.04+**, além de contextualizar seu uso em **C++**, explicando conceitos essenciais como compiladores, sistemas de build e APIs.  
O objetivo é oferecer uma visão técnica e prática sobre o funcionamento do Tesseract, permitindo sua integração eficiente em projetos de OCR desenvolvidos em C++.

---

## Sumário

- [1. Sobre o Tesseract OCR](#1-sobre-o-tesseract-ocr)
- [2. Pré-requisitos](#2-pré-requisitos)
- [3. Instalação no Windows 10](#3-instalação-no-windows-10)
- [4. Instalação no Ubuntu 20.04+](#4-instalação-no-ubuntu-2004)
- [5. Testando a instalação](#5-testando-a-instalação)
- [6. Integração com CMake e OpenCV](#6-integração-com-cmake-e-opencv)
- [7. Entendendo o contexto de C++](#7-entendendo-o-contexto-de-c)
- [8. Referências](#10-referências)

---

## 1. Sobre o Tesseract OCR

O **Tesseract OCR** é uma das bibliotecas mais consolidadas para **Reconhecimento Óptico de Caracteres (OCR)**, mantida atualmente pela Google.  
Ele é um software **open source**, multiplataforma e altamente configurável, capaz de extrair texto de imagens e documentos digitalizados.

Sua arquitetura é modular e compatível com diversas linguagens de programação. Em C++, o Tesseract oferece uma API nativa chamada **`TessBaseAPI`**, permitindo o processamento **local** (sem necessidade de internet) com alto desempenho e personalização.

**Principais características:**
- Processamento local (offline);
- Suporte a múltiplos idiomas e alfabetos;
- Integração direta com bibliotecas como **OpenCV** e **Leptonica**;
- Extensível para pipelines de visão computacional.

---

## 2. Pré-requisitos

Antes de instalar o Tesseract OCR, certifique-se de possuir os seguintes componentes:

| Componente | Descrição |
|-------------|------------|
| **Compilador C++** | GCC, MinGW ou MSVC, responsáveis por compilar o código-fonte. |
| **CMake** | Sistema de build multiplataforma para organizar e automatizar a compilação. |
| **OpenCV** | Biblioteca de visão computacional usada para pré-processar as imagens. |
| **IDE** | CLion, ambiente de desenvolvimento integrado da JetBrains, utilizado neste projeto para editar, compilar e depurar código C++.|
| **Acesso à internet** | Necessário apenas para baixar dependências e pacotes. |

> **Nota:** No ambiente de pesquisa, recomenda-se usar **Ubuntu** para evitar conflitos de path e dependências.

---
### Instalando e configurando o CLion (opcional, mas recomendado)

O **CLion** é a IDE utilizada neste projeto para gerenciar o código C++ e compilar os testes de OCR de forma prática.  
Ele fornece integração nativa com o **CMake**, além de recursos de depuração, autocomplete e gerenciamento de bibliotecas.

#### Passo a passo de instalação

**No Windows:**
1. Acesse [https://www.jetbrains.com/clion](https://www.jetbrains.com/clion) e baixe o instalador.
2. Execute o arquivo `.exe` e siga as instruções padrão.
3. Na primeira execução, o CLion solicitará um **compilador C++** — selecione o **MinGW** (ou instale-o se ainda não estiver disponível).
4. Verifique se o CMake foi detectado automaticamente (Configurações → Toolchains → CMake).

**No Ubuntu:**
```bash
sudo snap install clion --classic
```
ou via JetBrains Toolbox:
```bash
wget https://download.jetbrains.com/toolbox/jetbrains-toolbox-1.28.1.15219.tar.gz
tar -xzf jetbrains-toolbox-*.tar.gz
./jetbrains-toolbox*/jetbrains-toolbox
```

> **Dica:** Após a instalação, abra o projeto contendo o arquivo `CMakeLists.txt`, o CLion reconhecerá automaticamente as dependências e permitirá compilar e executar os testes do Tesseract diretamente pela interface.

---

## 3. Instalação no Windows 10

### Passo 1: Baixar o instalador do Tesseract
Acesse o site oficial: [Tesseract OCR GitHub](https://tesseract-ocr.github.io) e baixe o instalador `.exe` para Windows.

### Passo 2: Instalar o Tesseract
- Execute o instalador.
- Escolha o diretório (ex.: `C:\Program Files\Tesseract-OCR`).
- Selecione os idiomas desejados (por exemplo, inglês e português).

### Passo 3: Configurar variáveis de ambiente
1. Abra o menu Iniciar e procure por **"Editar variáveis de ambiente"**.  
2. Adicione o caminho:  
   ```
   C:\Program Files\Tesseract-OCR
   ```
   à variável **PATH** do sistema.
3. Verifique a instalação:
   ```cmd
   tesseract --version
   ```

### Passo 4: Configurar em projetos C++
- Inclua o diretório `include` do Tesseract no seu projeto.  
- Adicione as bibliotecas (`lib`) nas configurações de *linker* da IDE.

---

## 4. Instalação no Ubuntu 20.04+

### Passo 1: Atualizar pacotes
```bash
sudo apt update && sudo apt upgrade -y
```

### Passo 2: Instalar dependências
```bash
sudo apt install -y tesseract-ocr libtesseract-dev cmake g++ git
```

### Passo 3: Instalar idiomas adicionais (opcional)
```bash
sudo apt install -y tesseract-ocr-por tesseract-ocr-eng
```

### Passo 4: Verificar instalação
```bash
tesseract --version
```

---

## 5. Testando a instalação

Crie um arquivo simples e teste a execução:
```bash
tesseract imagem_exemplo.png resultado.txt
cat resultado.txt
```

Se o texto extraído for exibido corretamente, a instalação está funcional.

---

## 6. Integração com CMake e OpenCV

Para integrar o Tesseract a projetos C++ com OpenCV, utilize o seguinte `CMakeLists.txt` como base:

```cmake
cmake_minimum_required(VERSION 3.10)
project(OcrLab)

set(CMAKE_CXX_STANDARD 14)

# Encontra Tesseract e Leptonica
find_package(PkgConfig REQUIRED)
pkg_check_modules(TESS REQUIRED tesseract lept)

# Encontra OpenCV
find_package(OpenCV REQUIRED)

# === TesteUm ===
add_executable(TesteUm OCR/TestesTesseractOCR/TesteUm/testeUm.cpp)
target_include_directories(TesteUm PRIVATE ${TESS_INCLUDE_DIRS} ${OpenCV_INCLUDE_DIRS})
target_link_directories(TesteUm PRIVATE ${TESS_LIBRARY_DIRS})
target_link_libraries(TesteUm PRIVATE ${TESS_LIBRARIES} ${OpenCV_LIBS})

# === TesteDois ===
add_executable(TesteDois OCR/TestesTesseractOCR/TesteDois/testeDois.cpp)
target_include_directories(TesteDois PRIVATE ${TESS_INCLUDE_DIRS} ${OpenCV_INCLUDE_DIRS})
target_link_directories(TesteDois PRIVATE ${TESS_LIBRARY_DIRS})
target_link_libraries(TesteDois PRIVATE ${TESS_LIBRARIES} ${OpenCV_LIBS})

# === TesteTres ===
add_executable(TesteTres OCR/TestesTesseractOCR/TesteTres/testeTres.cpp)
target_include_directories(TesteTres PRIVATE ${TESS_INCLUDE_DIRS} ${OpenCV_INCLUDE_DIRS})
target_link_directories(TesteTres PRIVATE ${TESS_LIBRARY_DIRS})
target_link_libraries(TesteTres PRIVATE ${TESS_LIBRARIES} ${OpenCV_LIBS})

# === TesteErrosLocal ===
add_executable(TesteErrosLocal OCR/TestesTesseractOCR/TesteErrosLocal/testeErrosLocal.cpp)
target_include_directories(TesteErrosLocal PRIVATE ${TESS_INCLUDE_DIRS} ${OpenCV_INCLUDE_DIRS})
target_link_directories(TesteErrosLocal PRIVATE ${TESS_LIBRARY_DIRS})
target_link_libraries(TesteErrosLocal PRIVATE ${TESS_LIBRARIES} ${OpenCV_LIBS})

# === TesteErrosDataset ===
add_executable(TesteErrosDataset OCR/TestesTesseractOCR/TesteErrosDataset/testeErrosDataset.cpp)
target_include_directories(TesteErrosDataset PRIVATE ${TESS_INCLUDE_DIRS} ${OpenCV_INCLUDE_DIRS})
target_link_directories(TesteErrosDataset PRIVATE ${TESS_LIBRARY_DIRS})
target_link_libraries(TesteErrosDataset PRIVATE ${TESS_LIBRARIES} ${OpenCV_LIBS})
```

---

## 7. Entendendo o contexto de C++

O Tesseract é escrito em **C++**, e compreender o ambiente dessa linguagem é essencial para configurar corretamente o projeto.

### C++ vs Python
| Aspecto | C++ | Python |
|----------|------|--------|
| Tipo | Compilada | Interpretada |
| Execução | Traduz para código de máquina antes de rodar | Executa linha por linha |
| Desempenho | Mais rápido e otimizado | Mais simples de iniciar |
| Erros | Detectados em tempo de compilação | Detectados em tempo de execução |

**Compilador:** converte o código-fonte em binários executáveis.  
**Build System (CMake):** gerencia dependências, versões e links entre bibliotecas.

> O CMake é útil por garantir **reprodutibilidade** e **portabilidade** entre sistemas.

---

## 8. Referências

- Documentação oficial: [https://tesseract-ocr.github.io](https://tesseract-ocr.github.io)  
- Código-fonte: [https://github.com/tesseract-ocr/tesseract](https://github.com/tesseract-ocr/tesseract)  
- OpenCV Documentation: [https://docs.opencv.org](https://docs.opencv.org)  
- Stack Overflow (consultas técnicas diversas)  
