#include "FileReader.h"
#include "Parser.h"
#include "StatisticStorage.h"
#include "CSVFileWriter.h"
#include <iostream>

using std::string;
using std::cerr;
using std::vector;
using std::to_string;

int main(int argc, char** argv) {
    if (argc != 3) {
        cerr << "ОШИБКА: неверное количество аргументов\n" << "Пример использования: word_count input.txt output.csv\n";
        return 1;
    }

    FileReader reader(argv[1]);
    StatisticStorage statistics;

    while (reader.hasNext()) {
        Parser parser;
        statistics.addWords(parser.parse(reader.next()));
    }
    reader.close();
    
    vector<vector<string>> rows;
    rows.push_back({"Слово", "Частота", "%"});
    for (const auto& wordCount: statistics.getSortedStatistics()) {
        // слово частота %
        rows.push_back({wordCount.first, to_string(wordCount.second), to_string(statistics.getPercent(wordCount.first))});
    }

    CSVFileWriter writer(argv[2]);
    writer.write(rows);
    writer.close();
    return 0;
}


