#include "CSVFileWriter.h"
#include <fstream>
#include <iomanip>
#include <iostream>

using std::string;
using std::vector;
using std::cerr;

CSVFileWriter::CSVFileWriter(const string& fileName) {
    open(fileName);
}

void CSVFileWriter::open(const string& fileName) {
    outputFile.open(fileName);
    if (!outputFile.is_open()) {
        cerr << "ОШИБКА: не получилось открыть файл " << fileName << "\n";
    }
}

void CSVFileWriter::write(const vector<vector<string>>& rows) {
    for (const auto& row: rows) {
        // (слово_1, частота_1, %_1), (слово_2, частота_2, %_2), ...
        for (size_t i = 0; i < 3; i++) {
            outputFile << row[i];
            if (i + 1 < row.size()) {
                outputFile << ',';
            }
        }
        outputFile << "\n";
    }
}

void CSVFileWriter::close() {
    if (outputFile.is_open()) {
        outputFile.close();
    }
}

