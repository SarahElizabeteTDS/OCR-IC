#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <opencv2/opencv.hpp>
#include <iostream>

int main()
{
    const char* imagePath = "/home/sarahocr-pti/Projetos/OcrLab/OCR/ImagensTestes/testesDois/imagem.png";
    int box_count = 0;

    // Carrega a imagem original COLORIDA para desenho.
    cv::Mat original_color_img = cv::imread(imagePath, cv::IMREAD_COLOR);

    if (original_color_img.empty())
    {
        std::cerr << "ERRO: Falha ao carregar a imagem.\n";
        return 1;
    }

    // CRIA UMA CÓPIA APENAS EM ESCALA DE CINZA PARA O OCR
    cv::Mat gray_img;
    // Usar so escala de cinza, binarizacao simplifica demais e nao consegue diferir o que é letra e o que não é
    cv::cvtColor(original_color_img, gray_img, cv::COLOR_BGR2GRAY);

    // Inicializa o Tesseract (Idioma Inglês por causa da placa)
    tesseract::TessBaseAPI ocr;
    if (ocr.Init(NULL, "eng")) // 'por' ou 'eng' etc.
    {
        std::cerr << "ERRO: Falha ao inicializar OCR.\n";
        return 1;
    }

    // DEFINE A IMAGEM NO TESSERACT USANDO A MATRIZ EM ESCALA DE CINZA (1 CANAL)
    ocr.SetImage((uchar*)gray_img.data, gray_img.cols, gray_img.rows,
                 gray_img.channels(), gray_img.step1());

    ocr.Recognize(0);

    // Cria o CLONE colorido para desenhar sobre ele
    cv::Mat drawing_img;
    original_color_img.convertTo(drawing_img, CV_8UC3);

    // Itera e desenha
    tesseract::ResultIterator* ri = ocr.GetIterator();
    tesseract::PageIteratorLevel level = tesseract::RIL_WORD;

    if (ri != nullptr)
    {
        do
        {
            const char* word = ri->GetUTF8Text(level);
            float conf = ri->Confidence(level);

            int x1, y1, x2, y2;
            if (ri->BoundingBox(level, &x1, &y1, &x2, &y2) && word != nullptr) {

                // Imprime todos os resultados no console
                std::cout << "Encontrado: " << word << " | Confiança: " << conf << std::endl;
                box_count++;

                // Desenha retângulo VERDE
                cv::rectangle(drawing_img, cv::Point(x1, y1), cv::Point(x2, y2), cv::Scalar(0, 255, 0), 2);

                // Desenha texto VERMELHO
                cv::putText(drawing_img, word, cv::Point(x1, y1 + 20),
                            cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 0, 255), 2);


                delete[] word;
            }
        } while (ri->Next(level));
    }

    // Salva o resultado
    std::string outputPath = "../OCR/TestesTesseractOCR/TesteDois/resultado.png";
    cv::imwrite(outputPath, drawing_img);

    // Limpa
    ocr.End();

    return 0;
}