#include "FileReader.h"
#include <iostream>

using std::string;
using std::cerr;

FileReader::FileReader(const string& filePath) {
    open(filePath);
}

void FileReader::open(const string& filePath) {
    close();
    this->fileName = filePath;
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

void FileReader::reset() {
    open(fileName);
}


void FileReader::close() {
    inputFile.close();
}
