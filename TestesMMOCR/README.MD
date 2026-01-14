## Relatório de Dificuldades de Implementação da Biblioteca MMOCR

Com base nas experiências de instalação e configuração, a biblioteca MMOCR apresenta **barreiras significativas** que comprometem a viabilidade de seu uso no ambiente Windows, além de desafios persistentes no ambiente Linux.

---

## Principais Dificuldades Encontradas

A maior dificuldade na implementação reside na **dependência crítica do módulo `MMCV._ext`**, que faz parte da biblioteca MMCV (uma dependência fundamental do MMOCR).

### 1. Incompatibilidade com Windows
* **Extensões Específicas (`_ext`):** O MMCV possui extensões compiladas em C++ e CUDA (`_ext`) que **não estão disponíveis** nos pacotes do `pip` para o sistema operacional Windows.
* **Importação Obrigatória:** Mesmo ao tentar configurar o *inferencer* do MMOCR para rodar **exclusivamente na CPU**, a importação dessas extensões é obrigatória, resultando em falhas no teste inicial.
* **Compilação Manual Complexa:** A alternativa no Windows seria a compilação manual do MMCV, um processo descrito como **complexo e propenso a erros**.

### 2. Desafios no Linux e Sensibilidade à Versão
* **Falhas Persistentes:** Embora o ambiente Linux já possua os pacotes pré-compilados necessários, ainda ocorreram falhas por **conflito de versões** entre as dependências do MMCV e do MMOCR.
* **Sensibilidade a Versões (PyTorch/CUDA):** O módulo `MMCV._ext` exige uma instalação **compatível e precisa** com as versões do PyTorch e da CUDA da máquina. Qualquer desalinhamento entre essas versões é uma fonte potencial de erros.

---

## Comparação de Esforço vs. Benefício

| Cenário | Requisito do MMCV._ext | Observação |
| :--- | :--- | :--- |
| **Detecção de Texto** (Ex.: DBNet) | **Crucial** | Necessário para localizar o texto na imagem. |
| **Reconhecimento de Texto** (Ex.: CRNN) | Não é exigido | Uso é simplificado. |

O MMOCR é **consideravelmente mais difícil de instalar e configurar** em comparação com alternativas como EasyOCR e PaddleOCR, que funcionam sem depender de extensões compiladas específicas para o SO.

---

## Conclusão e Justificativa

A **rigidez e a complexidade** na instalação das dependências compiladas (especificamente o `MMCV._ext`) representam uma **barreira de entrada e manutenção muito elevada**. Os desafios não se limitam apenas ao Windows, mas persistem em Linux devido a conflitos de versão.

Considerando que bibliotecas alternativas oferecem uma funcionalidade semelhante com um processo de instalação **substancialmente mais simples e robusto**, o esforço e o tempo necessários para depurar e estabilizar o ambiente MMOCR **não se justificam**, mesmo que ele ofereça modelos potencialmente mais avançados.

### Recomendação

> **Abandonar o uso da biblioteca MMOCR** em favor de alternativas mais simples e estáveis, como **EasyOCR ou PaddleOCR**, para garantir a progressão eficiente do projeto.