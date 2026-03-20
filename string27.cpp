#include <iostream>
#include <string>
using namespace std;

// Пояснения, чтобы было понятней. Это не нейронка!
// Извлекает следующий токен из текста, начиная с позиции pos
string getToken(const string& text, size_t& pos) {
    while (pos < text.size() && text[pos] == ' ') pos++;
    size_t start = pos;
    while (pos < text.size() && text[pos] != ' ') pos++;
    string tok = text.substr(start, pos - start);
    // Убираем знаки препинания в конце
    while (!tok.empty() && (tok.back() == ',' || tok.back() == '.' || tok.back() == ';'))
        tok.pop_back();
    return tok;
}

bool isNumber(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

// "магазин" в UTF-8 занимает 14 байт
bool startsWithMagazin(const string& s) {
    const string prefix = "магазин";
    return s.size() >= prefix.size() && s.substr(0, prefix.size()) == prefix;
}

int main() {
    setlocale(LC_ALL, "");
    string text;
    cout << "Введите текст: ";
    getline(cin, text);

    // Собираем токены
    string tokens[1000];
    int n = 0;
    size_t pos = 0;
    while (pos < text.size()) {
        string t = getToken(text, pos);
        if (!t.empty()) tokens[n++] = t;
    }

    // Ищем паттерн: [в/В] [город] [число] [магазин*]
    for (int i = 0; i + 3 < n; i++) {
        if ((tokens[i] == "в" || tokens[i] == "В")
            && isNumber(tokens[i + 2])
            && startsWithMagazin(tokens[i + 3]))
        {
            cout << tokens[i + 1] << ": " << tokens[i + 2] << " магазинов" << endl;
        }
    }

    return 0;
}
