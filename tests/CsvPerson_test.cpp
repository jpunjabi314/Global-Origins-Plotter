#include <gtest/gtest.h>
#include <fstream>
#include <iostream>
#include <unordered_set>
#include "../src/CsvPersonReader.h"
#include "../src/Person.h"
#include "../src/PersonEnums.h" 

void createTestFile(const std::string& filename) {
    std::ofstream outfile(filename);
    
    outfile << "id,graduationYear,region,primaryOS,engineeringFocus,studyTime,courseLoad,favoriteColors,hobbies,languages\n";
    
    outfile << "U12345,2025,us-northeast,MacOS,computer_systems,night,4,blue-green,reading-coding,english-spanish\n";
    
    outfile << "JaneDoe,2028,china,Windows,robotics_ce,morning,5,red,gaming,mandarin\n";
    
    outfile.close();
}

class CsvPersonReaderTest : public ::testing::Test {
protected:
    std::string testFileName = "test_data_set.csv";

    void SetUp() override {
        createTestFile(testFileName);
    }

    void TearDown() override {
        std::remove(testFileName.c_str());
    }
};

// Test 1: Verify it reads the correct number of people
TEST_F(CsvPersonReaderTest, ReadsCorrectNumberOfLines) {
    CsvPersonReader reader(testFileName);
    std::vector<Person> people = reader.read();

    EXPECT_EQ(people.size(), 2);
}

// Test 2: Verify the fields of the first person are parsed correctly
TEST_F(CsvPersonReaderTest, ParsesFirstPersonCorrectly) {
    CsvPersonReader reader(testFileName);
    std::vector<Person> people = reader.read();

    ASSERT_FALSE(people.empty());
    const Person& p = people[0];

    EXPECT_EQ(p.getId(), "U12345");
    EXPECT_EQ(p.getGraduationYear(), 2025);
    EXPECT_EQ(p.getCourseLoad(), 4);
    
}

// Test 3: Verify the Set parsing (colors/hobbies/languages) logic
TEST_F(CsvPersonReaderTest, ParsesSetsCorrectly) {
    CsvPersonReader reader(testFileName);
    std::vector<Person> people = reader.read();
    
    ASSERT_GE(people.size(), 1);
    const Person& p = people[0];

    std::unordered_set<std::string> colors = p.getFavoriteColors();
    
    EXPECT_EQ(colors.size(), 2);
    EXPECT_TRUE(colors.find("blue") != colors.end());
    EXPECT_TRUE(colors.find("green") != colors.end());
    EXPECT_TRUE(colors.find("red") == colors.end());
}

// Test 4: Verify it handles a missing file gracefully
TEST(CsvPersonReaderStandalone, HandlesMissingFile) {
    CsvPersonReader reader("non_existent_file.csv");
    std::vector<Person> people = reader.read();
    
    EXPECT_TRUE(people.empty());
}
