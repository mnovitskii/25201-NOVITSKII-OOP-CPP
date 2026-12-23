#ifndef OOP_CPP_FILEREADER_H
#define OOP_CPP_FILEREADER_H

#include <fstream>
#include <string>

class FileReader {
public:
    explicit FileReader(const std::string& filePath);

    void open(const std::string& filePath); // открывает файл
    std::string next(); // возвращает следующую строку из файла
    bool hasNext(); // остались ли в файле непрочитанные данные
    void close(); // закрывает файл
    void reset();

private:
    std::ifstream inputFile;
    std::string fileName;
};

#endif //OOP_CPP_FILEREADER_H
