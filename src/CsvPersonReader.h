#ifndef CSVPERSONREADER_H
#define CSVPERSONREADER_H

#include "PersonReader.h"
#include <string>
#include <vector>

class CsvPersonReader : public PersonReader {
private:
    std::string filename;

public:
    CsvPersonReader(const std::string& filename);
    
    std::vector<Person> read() override;
};

#endif