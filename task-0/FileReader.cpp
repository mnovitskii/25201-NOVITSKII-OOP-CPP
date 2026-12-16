#include "FileReader.h"
#include <iostream>

using std::string;
using std::cerr;

FileReader::FileReader(const string& filePath) {
    open(filePath);
}

void FileReader::open(const string& filePath) {
    inputFile.open(filePath);
    if (!inputFile.is_open()) {
        cerr << "ОШИБКА: не получилось открыть файл " << filePath << "\n";
    }
}

bool FileReader::hasNext() {
    return inputFile.is_open() && !inputFile.eof(); // End Of File
}

string FileReader::next() {
    string line;
    if (hasNext()) {
        getline(inputFile, line);
    }
    return line;
}

void FileReader::close() {
    inputFile.close();
}
