#ifndef REGIONCOORDINATES_H
#define REGIONCOORDINATES_H

#include "PersonEnums.h"
#include <QGeoCoordinate>

inline QGeoCoordinate getRegionCenter(Region region) {
    switch (region) {
    // North America
    case Region::US_Northeast: return QGeoCoordinate(42.0, -74.0);
    case Region::US_Southeast: return QGeoCoordinate(34.0, -84.0);
    case Region::US_Midwest:   return QGeoCoordinate(41.0, -90.0);
    case Region::US_Southwest: return QGeoCoordinate(35.0, -106.0);
    case Region::US_West:      return QGeoCoordinate(38.0, -120.0);
    case Region::Canada_East:  return QGeoCoordinate(46.0, -72.0);
    case Region::Canada_West:  return QGeoCoordinate(51.0, -115.0);
    case Region::Mexico_North:    return QGeoCoordinate(28.0, -105.0); // Chihuahua region
    case Region::Caribbean:       return QGeoCoordinate(19.0, -72.0);  // Near Haiti/DR

    // Latin America
    case Region::Mexico_Central: return QGeoCoordinate(23.0, -102.0);
    case Region::South_America_North: return QGeoCoordinate(4.0, -72.0); // Colombia/Venezuela
    case Region::South_America_South: return QGeoCoordinate(-34.0, -58.0); // Argentina/Chile

    // Europe
    case Region::UK_Ireland:   return QGeoCoordinate(54.0, -2.0);
    case Region::Iberia:       return QGeoCoordinate(40.0, -4.0);
    case Region::France_Benelux: return QGeoCoordinate(48.0, 4.0);
    case Region::DACH:         return QGeoCoordinate(51.0, 10.0); // Germany/Austria/Swiss
    case Region::Nordics:      return QGeoCoordinate(60.0, 10.0);
    case Region::Eastern_Europe: return QGeoCoordinate(50.0, 20.0);
    case Region::Italy_Malta:  return QGeoCoordinate(42.0, 12.0);
    case Region::Greece_Cyprus: return QGeoCoordinate(39.0, 22.0);
    case Region::Balkans:      return QGeoCoordinate(44.0, 21.0);

    // Asia
    case Region::China:        return QGeoCoordinate(35.0, 105.0);
    case Region::Japan:        return QGeoCoordinate(36.0, 138.0);
    case Region::Korea:        return QGeoCoordinate(36.0, 128.0);
    case Region::South_Asia_India: return QGeoCoordinate(20.0, 77.0);
    case Region::Southeast_Asia_Mainland: return QGeoCoordinate(15.0, 100.0); // Thailand/Vietnam

    // Africa & Middle East (CORRECTED)
    case Region::Middle_East:  return QGeoCoordinate(29.0, 45.0); // Central Arabian Peninsula
    case Region::North_Africa: return QGeoCoordinate(28.0, 17.0); // Central Sahara/Libya
    case Region::West_Africa:  return QGeoCoordinate(10.0, 0.0);  // Near Ghana/Togo

    // Oceania
    case Region::Australia:    return QGeoCoordinate(-25.0, 133.0); // Alice Springs (Geographic Center)

    // Default/Unknown
    default: return QGeoCoordinate(0.0, 0.0); // Null Island


    }
}

#endif // REGIONCOORDINATES_H
