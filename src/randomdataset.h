#ifndef RANDOMDATASET_H
#define RANDOMDATASET_H

#include <vector>
#include <string>
#include <cstdlib>
#include "Person.h"
#include "RegionCoordinates.h"


class RandomDataSet {
public:
    static std::vector<Person> generateRandomData(int count);
};

#endif
