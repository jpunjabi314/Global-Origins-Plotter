#include <gtest/gtest.h>
#include "JSONPersonReader.h"

TEST(JSONPersonReaderTest, ReadsCorrectNumberOfPeople) {
    JSONPersonReader reader("tests/test_people.json");
    auto people = reader.read();
    EXPECT_EQ(people.size(), 2);
}
