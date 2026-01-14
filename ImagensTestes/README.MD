# Pasta de Imagens para Testes OCR

Esta pasta contém imagens utilizadas para testes de reconhecimento óptico de caracteres (OCR). Cada imagem foi organizada de acordo com o tipo de teste realizado.

## Estrutura da Pasta

- `testesUm/`
  - Contém a imagem de um **rótulo de sprite**.
  - Utilizada para testar a capacidade da biblioteca OCR em reconhecer textos inicialmente.

- `testesUm/`
  - Contém a imagem de uma **placa de carro**.
  - Utilizada para testar a detecção de textos em placas veiculares.

- `testesErros/`
  - Contém **10 imagens de placas veiculares**.
  - Essas imagens foram utilizadas para analisar casos de erro ou dificuldades das bibliotecas OCR durante os testes. (É um dataset muito básico e deverá ser expandido conforme a pesquisa evoluir)

## Observações

- As imagens de `testesUm` e `testesDois` representam casos únicos e são usadas como referência para testes básicos.
- A pasta `testesErros` serve como um mini dataset de validação para identificar limitações das bibliotecas em situações um pouco mais desafiadoras.

