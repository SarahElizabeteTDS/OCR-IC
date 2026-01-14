// main.cpp
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

// Estrutura para armazenar o resultado
struct OCRResult
{
   std::string text;
   float confidence; // escala 0..100 (Tesseract)
   int x1, y1, x2, y2; // bbox: top-left (x1,y1) -> bottom-right (x2,y2)
};


// Executa OCR por "word" usando o ResultIterator do Tesseract
std::vector<OCRResult> run_ocr_by_word(tesseract::TessBaseAPI* api, Pix* image) {
   std::vector<OCRResult> results;

   // Associa a imagem ao motor (No Tesseract, o motor é o código que analisa a imagem, identifica caracteres e palavras, e gera o texto)
   api->SetImage(image);

   // Força o reconhecimento (gera os resultados internos e o iterator)
   // Pode passar NULL como monitor (O monitor é um objeto opcional que você pode passar para o Tesseract para acompanhar o progresso do OCR, não é obrigatório)
   api->Recognize(nullptr);

   // Pega o iterator de resultados
   tesseract::ResultIterator* ri = api->GetIterator();
   tesseract::PageIteratorLevel level = tesseract::RIL_WORD; // iterar por palavras


   if (ri != nullptr)
   {
       do
       {
           // Pega o texto UTF-8 para o nível selecionado
           char* word = ri->GetUTF8Text(level);
           // Confiança para esse nível (0..100)
           float conf = ri->Confidence(level);


           // Bounding box: (x1,y1) top-left, (x2,y2) bottom-right
           int x1, y1, x2, y2;
           bool has_box = ri->BoundingBox(level, &x1, &y1, &x2, &y2);


           if (word != nullptr && has_box) {
               OCRResult r;
               r.text = std::string(word);
               r.confidence = conf;
               r.x1 = x1; r.y1 = y1; r.x2 = x2; r.y2 = y2;
               results.push_back(std::move(r));
           }


           // A documentação e exemplos do Tesseract mostram que o
           // ponteiro retornado por GetUTF8Text precisa ser liberado.
           if (word) delete[] word;
       } while (ri->Next(level));
   }


   // Obs: não delete o ri diretamente; ele é gerenciado pelo TessBaseAPI.
   return results;
}


int main(int argc, char** argv)
{
   // argumentos opcionais: <idioma>
   std::string lang = (argc > 2) ? argv[2] : "por"; // 'por' ou 'eng' etc.


   // Cria a API do Tesseract
   // Isso é uma API nativa
   tesseract::TessBaseAPI* api = new tesseract::TessBaseAPI();


   // Inicializa: primeiro argumento é path do tessdata (NULL = padrão), segundo é o idioma
   if (api->Init(NULL, lang.c_str()))
   {
       std::cerr << "Erro ao inicializar o Tesseract com idioma '" << lang << "'.\n";
       delete api;
       return 1;
   }

   // Carrega a imagem com Leptonica
   const char* imagePath = "/home/sarahocr-pti/Projetos/OcrLab/OCR/ImagensTestes/testesUm/imagemsprite.jpeg";
   Pix* image = pixRead(imagePath);


   if (!image)
   {
       std::cerr << "Erro ao ler a imagem: " << imagePath << std::endl;
       return 1;
   }


   // Roda OCR (por palavra)
   std::vector<OCRResult> results = run_ocr_by_word(api, image);


   // Imprime os resultados
   std::cout << std::fixed << std::setprecision(2);
   for (const auto& r : results)
   {
       // Normalizo a confiança para 0..1
       float conf_norm = r.confidence / 100.0f;
       // Construo bbox no estilo 4 pontos (top_left, top_right, bottom_right, bottom_left)
       std::cout << "BBox: [(" << r.x1 << "," << r.y1 << "), ("
                 << r.x2 << "," << r.y1 << "), ("
                 << r.x2 << "," << r.y2 << "), ("
                 << r.x1 << "," << r.y2 << ")]"
                 << "  Texto: \"" << r.text << "\""
                 << "  Confiança: " << conf_norm << " (" << r.confidence << ")\n";
   }
   // Limpeza
   api->End();
   pixDestroy(&image);
   delete api;
   return 0;
}