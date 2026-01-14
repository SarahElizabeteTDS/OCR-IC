# Teste 3 – OCR em Tempo Real com Câmera e Tesseract OCR

## Objetivo

Testar a capacidade da biblioteca **Tesseract OCR** de reconhecer textos em tempo real capturados pela webcam do computador.

## Descrição do Processo

Neste experimento, foi desenvolvida uma aplicação em **C++** que utiliza a câmera do dispositivo para capturar imagens em tempo real. O objetivo é avaliar o desempenho do **Tesseract OCR** em situações dinâmicas, onde o texto pode variar em posição, iluminação e outros fatores.

### Bibliotecas utilizadas:

- **Tesseract OCR**: reconhecimento de texto em português.
- **Leptonica**: processamento de imagens usado internamente pelo Tesseract.
- **OpenCV**: captura de vídeo, pré-processamento e anotação dos frames.

## Etapas do Processo

1. **Inicialização do OCR**  
O Tesseract foi inicializado com suporte ao idioma **português** (`por.traineddata`), garantindo melhor desempenho para textos nesta língua.


2. **Abertura da câmera**  

    A câmera padrão do sistema foi selecionada com o comando:
   ```cpp
   cv::VideoCapture cap(0);
   ```
   
3. **Pré-processamento da imagem**

    Cada frame capturado foi convertido para **escala de cinza**, melhorando a precisão do OCR:
    
    ```cpp
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

4. **Reconhecimento de texto**

    O frame processado foi passado para o Tesseract:
      ```cpp
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    ```
   O texto reconhecido foi recuperado: 
    ```cpp
    std::string texto = std::string(ocr.GetUTF8Text());    
    ```
    O nível de confiança médio foi calculado:    
    ```cpp
    float confianca = ocr.MeanTextConf() / 100.0;    
    ```
   Apenas textos com confiança superior a 0.5 foram exibidos.


5. **Exibição do vídeo anotado**

    Para os resultados considerados válidos, foram adicionados ao frame:

   - Uma caixa verde de destaque.

   - O valor da confiança em vermelho.

   - O texto reconhecido em vermelho logo abaixo.
   
    Exemplo de código:
    
    ```cpp
    cv::rectangle(frame, cv::Point(20, 40), cv::Point(frame.cols - 20, 100), cv::Scalar(0, 255, 0), 2);
    
    std::string conf_str = "Conf: " + std::to_string(confianca);
    cv::putText(frame, conf_str, cv::Point(25, 65), cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 0, 255), 2);
    
    cv::putText(frame, texto, cv::Point(25, 95), cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 0, 255), 2);
    ```
   
6. **Finalização**

   O programa foi configurado para encerrar quando a tecla "q" fosse pressionada:
    ```cpp
    if (cv::waitKey(1) == 'q') break;
    ```
   Ao sair:
     ```cpp
    cap.release();
    cv::destroyAllWindows();
    ```
   - A câmera é liberada.
   - Todas as janelas abertas pelo OpenCV são fechadas corretamente.