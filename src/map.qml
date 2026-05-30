import QtQuick 2.0
import QtLocation 6.4
import QtPositioning 6.4

Rectangle {
    id: mapContainer

    // ListModel stores marker data (latitude, longitude, color, size, count)
    ListModel {
        id: markerModel
    }

    // Function called from C++ to add a marker
    // Arguments:
    // lat, lon: location
    // colorCode: color of the circle
    // size: size of the circle
    // count: number of people in the region
        function addMarker(lat, lon, colorCode, size, count) {

            // Define a small tolerance for coordinate comparison (e.g., 0.0001 degrees)
            var TOLERANCE = 0.0001;
            var foundIndex = -1;

            // 1. SEARCH FOR EXISTING MARKER
            for (var i = markerModel.count - 1; i >= 0; --i) {
                var item = markerModel.get(i);

                // Check if coordinates are within the defined tolerance
                var latMatch = Math.abs(item.latitude - lat) < TOLERANCE;
                var lonMatch = Math.abs(item.longitude - lon) < TOLERANCE;

                if (latMatch && lonMatch) {
                    foundIndex = i;
                    break;
                }
            }

            // 2. APPLY UPDATE OR APPEND NEW
            if (foundIndex !== -1) {
                // A. UPDATE EXISTING MARKER
                var existingItem = markerModel.get(foundIndex);

                var newCount = existingItem.markerCount + count;

                // Recalculate size based on the new total count (mirroring C++ logic)
                // C++: Base size 20px + 10px for every person found, max 100
                var newSize = Math.min(20 + (newCount * 10), 100);

                // Keep the original cluster color (red)
                var finalColor = existingItem.colorCode;

                markerModel.set(foundIndex, {
                    "latitude": lat,
                    "longitude": lon,
                    "colorCode": finalColor,
                    "markerSize": newSize,
                    "markerCount": newCount
                });

            } else {
                // B. APPEND NEW MARKER (This happens if the region was previously empty)
                markerModel.append({
                    "latitude": lat,
                    "longitude": lon,
                    "colorCode": colorCode,
                    "markerSize": size,
                    "markerCount": count
                });
            }
        }

    // Map plugin (OpenStreetMap)
    function clearMarkers() {
        markerModel.clear();
    }

    Plugin {
        id: mapPlugin
        name: "osm"
    }


    // Map object to display
    Map {
        id: map

        anchors.fill: parent
        plugin: mapPlugin
        zoomLevel: 1
        center: QtPositioning.coordinate(0, 0)

        // Display markers from model
        MapItemView {
            model: markerModel
            delegate: MapQuickItem {
                coordinate: QtPositioning.coordinate(latitude, longitude)

                anchorPoint.x: sourceItem.width / 2
                anchorPoint.y: sourceItem.height / 2

                // Circle marker
                sourceItem: Rectangle {
                    width: markerSize
                    height: markerSize
                    radius: markerSize / 2
                    color: colorCode
                    border.width: 2
                    border.color: "white"

                    //Text showing count
                    Text {
                        anchors.centerIn: parent
                        text: markerCount
                        color: "white"
                        font.bold: true
                        font.pixelSize: 12 // Adjust size if needed

                        // Optional: Ensure text doesn't spill out if the circle is tiny
                        fontSizeMode: Text.Fit
                        minimumPixelSize: 8
                        width: parent.width * 0.8
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }
            }
        }
    }
}
