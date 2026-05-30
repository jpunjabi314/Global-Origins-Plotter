#include "randomdataset.h"


std::vector<Person> RandomDataSet::generateRandomData(int count)
{
    std::vector<Person> randomPeople;

    std::vector<Region> regions = {
        // North America
        Region::US_Northeast,
        Region::US_Southeast,
        Region::US_Midwest,
        Region::US_Southwest,
        Region::US_West,
        Region::Canada_East,
        Region::Canada_West,
        Region::Mexico_North,
        Region::Caribbean,

        // Latin America
        Region::Mexico_Central,
        Region::South_America_North,
        Region::South_America_South,

        // Europe
        Region::UK_Ireland,
        Region::Iberia,
        Region::France_Benelux,
        Region::DACH,
        Region::Nordics,
        Region::Eastern_Europe,
        Region::Italy_Malta,
        Region::Greece_Cyprus,
        Region::Balkans,

        // Asia
        Region::China,
        Region::Japan,
        Region::Korea,
        Region::South_Asia_India,
        Region::Southeast_Asia_Mainland,

        // Africa & Middle East
        Region::Middle_East,
        Region::North_Africa,
        Region::West_Africa,

        // Oceania
        Region::Australia
    };

    // Ensure we have regions to pick from
    if (regions.empty()) {
        return randomPeople;
    }

    for(int i = 0; i < count; ++i) {
        Region randomRegion = regions[rand() % regions.size()];

        std::string id = "RandomUser_" + std::to_string(i);

        randomPeople.emplace_back(
            id,
            2026,
            randomRegion,
            PrimaryOS::Windows,
            EngineeringFocus::Computer_Systems,
            StudyTime::Night,
            4
            );
    }
    return randomPeople;
}
