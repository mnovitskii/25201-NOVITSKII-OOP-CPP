#ifndef OOP_CPP_CSVFILEWRITER_H
#define OOP_CPP_CSVFILEWRITER_H

#include <string>
#include <vector>
#include <fstream>

class CSVFileWriter {
public:
    explicit CSVFileWriter(const std::string& fileName);

    void open(const std::string& fileName);
    void write(const std::vector<std::vector<std::string>>& rows);
    void close();

private:
    std::ofstream outputFile;
};

#endif //OOP_CPP_CSVFILEWRITER_H
