#ifndef JSONPERSONREADER_H
#define JSONPERSONREADER_H

#include "PersonReader.h"
#include <string>
#include <vector>
#include <QString>

class JsonPersonReader : public PersonReader {
private:
    QString url;

public:
    JsonPersonReader(const QString& url);

    // Reads data from the URL provided in the constructor
    std::vector<Person> read() override;
};

#endif // JSONPERSONREADER_H
