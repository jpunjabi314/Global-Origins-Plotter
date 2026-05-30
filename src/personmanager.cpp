#include "personmanager.h"
#include <QDebug>

#include "CsvPersonReader.h"
#include "JSONPersonReader.h"
#include "randomdataset.h"

PersonManager::PersonManager() {}

void PersonManager::loadData(DataSource source, const QString& inputParam)
{
    currentData.clear();

    if (source == DataSource::CSV) {
        qDebug() << "Manager: Loading CSV Strategy";
        CsvPersonReader reader(":/class_data_set.csv");
        currentData = reader.read();
    }
    else if (source == DataSource::JSON) {
        qDebug() << "Manager: Loading JSON Strategy with URL:" << inputParam;
        JsonPersonReader reader(inputParam);
        currentData = reader.read();
    }
    else if (source == DataSource::RANDOM) {
        int count = inputParam.toInt();
        qDebug() << "Manager: Generating Random Data Count:" << count;
        currentData = RandomDataSet::generateRandomData(count);
    }
    else {
        qWarning() << "Manager: Unknown DataSource provided.";
    }
}

const std::vector<Person>& PersonManager::getData() const {
    return currentData;
}

void PersonManager::clearData() {
    currentData.clear();
}
