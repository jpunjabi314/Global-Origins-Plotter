#ifndef PERSONMANAGER_H
#define PERSONMANAGER_H

#include <vector>
#include <QString>
#include "Person.h"
#include "PersonEnums.h"
#include "PersonReader.h"

class PersonManager
{
public:    
    enum class DataSource {
        CSV,
        JSON,
        RANDOM
    };

    PersonManager();

    void loadData(DataSource source, const QString& inputParam = "");

    const std::vector<Person>& getData() const;

    void clearData();

private:
    std::vector<Person> currentData;
};

#endif // PERSONMANAGER_H
