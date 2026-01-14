#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <iostream>
#include <regex>
#include <map>
#include <filesystem>
#include <string>
#include <algorithm>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

string limparTexto(const string& texto) {
    string limpo;
    for (char c : texto) {
        if (isalnum((unsigned char)c)) {
            limpo += toupper(c);
        }
    }
    return limpo;
}

int levenshtein(const string& s1, const string& s2) {
    int n = s1.size();
    int m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));

    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            dp[i][j] = min({
                dp[i - 1][j] + 1,
                dp[i][j - 1] + 1,
                dp[i - 1][j - 1] + cost
            });
        }
    }
    return dp[n][m];
}

// ---------------- FILTRAR PLACA ----------------
string filtrarPlaca(const vector<string>& textos) {
    regex padraoPlaca("^[A-Z]{3}[0-9]{4}$", regex_constants::icase);

    for (const auto& txt : textos) {
        string txtLimpo = limparTexto(txt);
        if (regex_match(txtLimpo, padraoPlaca)) {
            return txtLimpo;
        }
    }

    if (!textos.empty()) {
        return limparTexto(textos.back());
    }
    return "";
}

string extrairPlaca(const string& filename) {
    // Remove sufixos do tipo "_png.rf.asda123.png"
    regex rgx("^(.*?)(_png|_jpg|)_.*");
    smatch match;

    string base = filename;
    if (regex_match(filename, match, rgx)) {
        base = match[1];
    }

    return limparTexto(base);
}


int main() {
    string baseImages = "../placas-brasil-no2nm-vty6r/train/images/";

    map<string, string> textosCorretos;

    cout << "Carregando dataset do Roboflow..." << endl;

    for (const auto& entry : fs::directory_iterator(baseImages)) {
        if (entry.is_regular_file()) {
            string nomeArquivo = entry.path().filename().string();
            string placa = extrairPlaca(entry.path().stem().string());
            if (!placa.empty()) {
                textosCorretos[nomeArquivo] = placa;
            }
        }
    }

    cout << "Total de imagens detectadas no dataset: "
         << textosCorretos.size() << endl;

    // ---------------- INICIALIZAR TESSERACT ----------------
    tesseract::TessBaseAPI ocr;
    if (ocr.Init(NULL, "eng")) {
        cerr << "Erro ao inicializar Tesseract" << endl;
        return 1;
    }

    int totalCaracteres = 0;
    int totalErros = 0;

    // ============= LOOP PRINCIPAL DO OCR =================
    for (auto& [nomeImagem, textoCorreto] : textosCorretos) {

        string caminhoImagem = baseImages + nomeImagem;
        cout << "\nProcessando " << nomeImagem << "..." << endl;

        Pix* image = pixRead(caminhoImagem.c_str());
        if (!image) {
            cerr << "Erro ao carregar imagem: " << caminhoImagem << endl;
            continue;
        }

        ocr.SetImage(image);
        char* outText = ocr.GetUTF8Text();
        string textoReconhecido(outText ? outText : "");
        delete[] outText;
        pixDestroy(&image);

        vector<string> lista = { textoReconhecido };
        string textoFiltrado = filtrarPlaca(lista);

        string textoReconhecidoLimpo = limparTexto(textoFiltrado);
        string textoCorretoLimpo = limparTexto(textoCorreto);

        int distancia = levenshtein(textoCorretoLimpo, textoReconhecidoLimpo);

        totalErros += distancia;
        totalCaracteres += textoCorretoLimpo.size();

        double cer = (double)distancia / textoCorretoLimpo.size();

        // PRINT
        cout << " → OCR:  " << textoReconhecidoLimpo << endl;
        cout << " → GT:   " << textoCorretoLimpo << endl;
        cout << " → CER:  " << cer * 100 << "%" << endl;
        cout << "----------------------------------" << endl;
    }

    double cerMedio = (double)totalErros / totalCaracteres;
    cout << "\nCER médio (Character Error Rate): "
         << cerMedio * 100 << "%" << endl;

    ocr.End();
    return 0;
}
