#include "JSONPersonReader.h"
#include "PersonEnums.h"

#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QEventLoop>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonValue>
#include <QUrl>
#include <QVariant>
#include <iostream>
#include <sstream> // Required for stringstream
#include <unordered_set>
#include <QDebug>

// Constructor: Save the URL so we know where to download the JSON data from
JsonPersonReader::JsonPersonReader(const QString& url) : url(url) {}

// Converts JSON data into a set of strings (two cases) and remove duplicates
static std::unordered_set<std::string> jsonToSet(const QJsonValue& value) {
    std::unordered_set<std::string> result;

    // Case 1: ["X", "X"]
    if (value.isArray()) {
        QJsonArray arr = value.toArray();
        for (const auto& item : arr) {
            result.insert(item.toString().toStdString());
        }
        // Case 2: "X-X"
    } else if (value.isString()) {
        std::string s = value.toString().toStdString();
        std::stringstream ss(s);
        std::string item;
        // Split by dashes
        while (std::getline(ss, item, '-')) {
            if (!item.empty()) result.insert(item);
        }
    }
    return result;
}

// Downloads JSON data from a URL and turns each JSON object into a Person and Returns a list of all the people found in the JSON
std::vector<Person> JsonPersonReader::read() {
   // This will hold all the Person objects we create
    std::vector<Person> people;

    // 1. Setup Network Manager
    QNetworkAccessManager manager;

    // Create URL first, then set it on the request object explicitly.
    QUrl qUrl(url);
    QNetworkRequest request;
    request.setUrl(qUrl);

    // 2. Perform Synchronous Request using QEventLoop
    QNetworkReply* reply = manager.get(request);
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    // 3. Check for Errors
    if (reply->error() != QNetworkReply::NoError) {
        std::cerr << "Network Error: " << reply->errorString().toStdString() << std::endl;
        reply->deleteLater();
        return people;
    }

    // 4. Parse JSON
    QByteArray data = reply->readAll();
    reply->deleteLater();

    // Debug: Print first 100 chars to verify content structure in Application Output
    qDebug() << "JSON Data Start:" << data.left(100);

    // Try to turn the raw data into a JSON document
    QJsonDocument doc = QJsonDocument::fromJson(data);

    if (doc.isNull()) {
        std::cerr << "Error: Failed to parse JSON document." << std::endl;
        return people;
    }

    // Check if parsing worked
    QJsonArray rootArray;

    // Case 1: Check if it is an Array OR an Object wrapping an array
    if (doc.isArray()) {
        rootArray = doc.array();
        // Case 2: JSON is an object that contains an array
    } else if (doc.isObject()) {
        QJsonObject rootObj = doc.object();

        // Try to find the array in common keys
        if (rootObj.contains("people") && rootObj["people"].isArray()) {
            rootArray = rootObj["people"].toArray();
        } else if (rootObj.contains("users") && rootObj["users"].isArray()) {
            rootArray = rootObj["users"].toArray();
        } else {
            std::cerr << "Error: Root is an Object, but could not find 'people' or 'users' array." << std::endl;
            qDebug() << "Available Root Keys:" << rootObj.keys();
            return people;
        }
    } else {
        std::cerr << "Error: JSON root is neither Array nor Object." << std::endl;
        return people;
    }

    // 5. Iterate and Create Person Objects
    for (const QJsonValue& val : rootArray) {
        if (!val.isObject()) continue;

        QJsonObject obj = val.toObject();

        try {
            // Extract fields
            std::string id = obj["id"].toString().toStdString();

            // Handle graduation year (check if string or int in JSON)
            int gradYear = 0;
            if (obj["graduation_year"].isString())
                gradYear = std::stoi(obj["graduation_year"].toString().toStdString());
            else
                gradYear = obj["graduation_year"].toInt();

            // Use your existing parse helpers from PersonEnums.h
            Region region = parse_region(obj["region"].toString().toStdString());
            PrimaryOS os = parse_primary_os(obj["primary_os"].toString().toStdString());
            EngineeringFocus focus = parse_engineering_focus(obj["engineering_focus"].toString().toStdString());
            StudyTime studyTime = parse_study_time(obj["study_time"].toString().toStdString());

            // Course load might also be text or number
            int courseLoad = 0;
            if (obj["course_load"].isString())
                courseLoad = std::stoi(obj["course_load"].toString().toStdString());
            else
                courseLoad = obj["course_load"].toInt();

            // Handle Sets (Arrays or Strings)
            auto colors = jsonToSet(obj["favorite_colors"]);
            auto hobbies = jsonToSet(obj["hobbies"]);
            auto languages = jsonToSet(obj["spoken_languages"]);

            // Create and store the Person
            people.emplace_back(id, gradYear, region, os, focus, studyTime, courseLoad, colors, hobbies, languages);

        } catch (const std::exception& e) {
            std::cerr << "Error parsing JSON object: " << e.what() << std::endl;
        }
    }

    // Return the list of all people we successfully created
    return people;
}

