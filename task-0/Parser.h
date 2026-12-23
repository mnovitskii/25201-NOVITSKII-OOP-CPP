#ifndef OOP_CPP_PARSER_H
#define OOP_CPP_PARSER_H

#include <string>
#include <list>


class Parser {
public:
    static std::list<std::string> parse(const std::string& line); // разбивает строку на слова
};

#endif //OOP_CPP_PARSER_H
