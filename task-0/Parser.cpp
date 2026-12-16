#include "Parser.h"
#include <cctype>

using std::string;
using std::list;

list<string> Parser::parse(const string& line) {
    list<string> words;
    string word;
    for (const char ch: line) { // проходит по всем символам строки
        if (isalnum(ch)) {
            // если символ это буква или цифра(не разделитель), то добавляем его к слову
            word += tolower(ch);
        }
        else if (!word.empty()) {
            // если слово не пустое, то добавляем его в список
            words.push_back(word);
            word.clear();
        }
    }
    if (!word.empty()) {
        // добавляем в список последнее слово в строке
        words.push_back(word);
    }
    return words;
}


