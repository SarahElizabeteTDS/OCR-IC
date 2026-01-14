#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <iostream>
#include <regex>
#include <map>
#include <filesystem>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// Função para limpar o texto (regex + upper)
string limparTexto(const string& texto) {
    string limpo;
    for (char c : texto)
    {
        if (isalnum((unsigned char)c))
        {
            limpo += toupper(c);
        }
    }
    return limpo;
}

// Função para calcular distância de Levenshtein
int levenshtein(const string& s1, const string& s2) {
    int n = s1.size();
    int m = s2.size();
    vector<vector<int>> dp(n+1, vector<int>(m+1));

    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            int cost = (s1[i-1] == s2[j-1]) ? 0 : 1;
            dp[i][j] = min({dp[i-1][j] + 1, dp[i][j-1] + 1, dp[i-1][j-1] + cost});
        }
    }
    return dp[n][m];
}

// Filtrar texto para formato de placa
string filtrarPlaca(const vector<string>& textos){
    regex padraoPlaca("^[A-Z]{3}[0-9]{4}$", regex_constants::icase);

    for (const auto& txt : textos)
    {
        string txtLimpo = limparTexto(txt);
        if (regex_match(txtLimpo, padraoPlaca))
        {
            return txtLimpo;
        }
    }

    if (!textos.empty())
    {
        return limparTexto(textos.back());
    }
    return "";
}

int main()
{
    // Map de imagens e textos esperados
    map<string, string> textosCorretos = {
        {"img1.png", "AYO9034"},
        {"img2.png", "AZJ6991"},
        {"img3.png", "FBZ9581"},
        {"img4.png", "HPM9362"},
        {"img5.png", "JGZ3298"},
        {"img6.png", "JOG9221"},
        {"img7.png", "JPQ9870"},
        {"img8.png", "JQV5526"},
        {"img9.png", "JRD2238"},
        {"img10.png", "JSK5419"}
    };

    string baseDir = "../OCR/ImagensTestes/testesErros/";
    tesseract::TessBaseAPI ocr;
    if (ocr.Init(NULL, "eng"))// 'por' ou 'eng' etc.
    {
        cerr << "Erro ao inicializar Tesseract" << endl;
        return 1;
    }

    int totalCaracteres = 0;
    int totalErros = 0;

    for (auto& [nomeImagem, textoCorreto] : textosCorretos)
    {
        string caminhoImagem = baseDir + nomeImagem;
        Pix* image = pixRead(caminhoImagem.c_str());
        if (!image)
        {
            cerr << "Erro ao carregar imagem: " << caminhoImagem << endl;
            continue;
        }

        ocr.SetImage(image);
        char* outText = ocr.GetUTF8Text();
        string textoReconhecido(outText ? outText : "");
        delete[] outText;
        pixDestroy(&image);

        // O tesseract retorna um texto completo, então transformamos em vetor de 1 elemento
        vector<string> lista = {textoReconhecido};
        string textoFiltrado = filtrarPlaca(lista);

        string textoReconhecidoLimpo = limparTexto(textoFiltrado);
        string textoCorretoLimpo = limparTexto(textoCorreto);

        int distancia = levenshtein(textoCorretoLimpo, textoReconhecidoLimpo);
        totalErros += distancia;
        totalCaracteres += textoCorretoLimpo.size();

        double cer = (double)distancia / textoCorretoLimpo.size();

        cout << nomeImagem << " -> CER: " << cer * 100 << "%" << endl;
        cout << "Reconhecido: " << textoReconhecidoLimpo << endl;
        cout << "Esperado:    " << textoCorretoLimpo << endl;
        cout << "---" << endl;
    }

    double cerMedio = (double)totalErros / totalCaracteres;
    cout << "\nCharacter Error Rate (CER) média: " << cerMedio * 100 << "%" << endl;

    ocr.End();
    return 0;
}
