#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    // Inicializa o Tesseract OCR
    tesseract::TessBaseAPI ocr;
    if (ocr.Init(nullptr, "por")) // 'por' ou 'eng' etc.
    {
        std::cerr << "Erro: Não foi possível inicializar o Tesseract.\n";
        return 1;
    }

    // Abre a câmera
    cv::VideoCapture cap(0);
    if (!cap.isOpened())
    {
        std::cerr << "Erro: Não foi possível acessar a câmera.\n";
        return 1;
    }

    cv::Mat frame;
    while (true)
    {
        cap >> frame;
        if (frame.empty())
        {
            std::cerr << "Erro ao capturar frame.\n";
            break;
        }

        // Converte para escala de cinza (OCR funciona melhor)
        cv::Mat gray;
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

        // Define imagem para o Tesseract
        ocr.SetImage(gray.data, gray.cols, gray.rows, 1, gray.step);

        // Extrai o texto
        std::string texto = std::string(ocr.GetUTF8Text());
        float confianca = ocr.MeanTextConf() / 100.0; // 0.0 a 1.0

        // Se confiança razoável, desenha na tela, diminui em relação com o easyOCR
        if (confianca > 0.5 && !texto.empty())
        {
            cv::rectangle(frame, cv::Point(20, 40), cv::Point(frame.cols - 20, 100), cv::Scalar(0, 255, 0), 2);

            std::string conf_str = "Conf: " + std::to_string(confianca);
            cv::putText(frame, conf_str, cv::Point(25, 65), cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 0, 255), 2);

            cv::putText(frame, texto, cv::Point(25, 95), cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 0, 255), 2);
        }

        // Exibe o frame
        cv::imshow("OCR em Tempo Real", frame);

        // Sai ao pressionar 'q'
        if (cv::waitKey(1) == 'q') break;
    }

    cap.release();
    cv::destroyAllWindows();
    ocr.End();
    return 0;
}
