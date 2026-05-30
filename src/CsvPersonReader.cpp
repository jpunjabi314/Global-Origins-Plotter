#include "CsvPersonReader.h"
#include <QFile>
#include <QString>
#include <QTextStream>
#include "PersonEnums.h"
#include <iostream>
#include <sstream>
#include <unordered_set>
#include <vector>

using namespace std;

// Initialize the reader with the path to the CSV file
CsvPersonReader::CsvPersonReader(const std::string &filename)
    : filename(filename)
{}

// Splits a string into pieces based on a delimiter, removes duplicates, and removes extra spacing
static unordered_set<string> splitToSet(const string &s, char delimiter)
{
    unordered_set<std::string> tokens;
    string token;
    istringstream tokenStream(s);
    // Cut the string wherever we see the delimiter    
    while (getline(tokenStream, token, delimiter)) {
        if (!token.empty()) {
            // Trim leading whitespace
            auto first = token.find_first_not_of(' ');
            if (string::npos != first) {
                // Trim trailing whitespace
                auto last = token.find_last_not_of(' ');
                // Insert the trimmed token into the set
                tokens.insert(token.substr(first, (last - first + 1)));
            }
        }
    }
    return tokens;
}

// Reads CSV file and turns each line into a person object
vector<Person> CsvPersonReader::read()
{
    vector<Person> people;
    
    // Convert our filename to a format Qt understands
    QString qFilename = QString::fromStdString(filename);
    QFile file(qFilename);

    // QIODevice::Text ensures line endings are handled correctly
    // QIODevice::ReadOnly specifies the file is opened for reading
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        cout << "Error: Could not open file " << filename << std::endl;
        return people;
    }

    QTextStream in(&file);

    // Skip header line if not empty
    if (!in.atEnd()) {
        in.readLine();
    }

    // Loop through the file using Qt's QTextStream
    while (!in.atEnd()) {
        QString qLine = in.readLine();

        // CONVERSION: Convert Qt String back to std::string
        // This allows us to keep your EXACT existing parsing logic below.
        string line = qLine.toStdString();

        // --- EXISTING LOGIC STARTS HERE ---
        stringstream ss(line);
        string segment;
        vector<string> row;
        
        // Uses getline with the stringstream and a comma delimiter to split the line into segments (CSV fields)
        while (getline(ss, segment, ',')) {
            row.push_back(segment);
        }
        
        // Data size validation
        if (row.size() < 10)
            continue;

        try {
            string id = row[0];
            int gradYear = stoi(row[1]);
            // These parsers (parse_region, etc.) expect std::string,
            // which is why we converted the line back to std::string above.
            Region region = parse_region(row[2]);
            PrimaryOS os = parse_primary_os(row[3]);
            EngineeringFocus focus = parse_engineering_focus(row[4]);
            StudyTime studyTime = parse_study_time(row[5]);
            int courseLoad = stoi(row[6]);
            
            // Calls the helper function to split the string into a set of unique, trimmed values
            auto colors = splitToSet(row[7], '-');
            auto hobbies = splitToSet(row[8], '-');
            auto languages = splitToSet(row[9], '-');
            
            // Constructs a new Person object in place at the end of the 'people' vector
            people.emplace_back(
                id, gradYear, region, os, focus, studyTime, courseLoad, colors, hobbies, languages);
        } catch (const exception &e) {
            cout << "Skipping invalid line: " << line << " (" << e.what() << ")" << endl;
        }
        // --- EXISTING LOGIC ENDS HERE ---
    }
    
    // Closes the QFile object (releases the file handle)
    file.close();
    return people;
}
