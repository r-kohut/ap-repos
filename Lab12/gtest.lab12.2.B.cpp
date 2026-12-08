#include <gtest/gtest.h>
#include <cstdlib>
#include <filesystem>

#define main lab_main
#include "lab12.2.B.cpp"
#undef main

class StatisticsTest : public ::testing::Test {
protected:
    std::filesystem::path dir;

    void SetUp() override {
        auto path = (std::filesystem::temp_directory_path() / "lab12-XXXXXX").string();
        ASSERT_NE(mkdtemp(path.data()), nullptr);
        dir = path;
    }

    void TearDown() override {
        if (!dir.empty()) std::filesystem::remove_all(dir);
    }
};

TEST_F(StatisticsTest, MixedGroup) {
    auto name = (dir / "students.bin").string();
    Student a{}, b{}, c{};
    a.specialty = Specialty::ComputerScience;
    a.physics = 5; a.math = 4; a.third.programming = 5;
    b.specialty = Specialty::Informatics;
    b.physics = 3; b.math = 4; b.third.numericalMethods = 5;
    c.specialty = Specialty::Labor;
    c.physics = 4; c.math = 3; c.third.pedagogy = 4;

    std::ofstream out(name, std::ios::binary);
    for (const Student& s : {a, b, c}) writeValue(out, s);
    closeOutput(out);
    Statistics result = calculateStatistics(name);
    ASSERT_EQ(result.count, 3);
    EXPECT_EQ(result.highestSum, 14);
    EXPECT_EQ(result.goodPhysics, 2);
}

TEST_F(StatisticsTest, EmptyFile) {
    auto name = (dir / "empty.bin").string();
    std::ofstream(name, std::ios::binary).close();
    Statistics result = calculateStatistics(name);
    EXPECT_EQ(result.count, 0);
    EXPECT_EQ(result.goodPhysics, 0);
    EXPECT_EQ(result.highestSum, 0);
}

TEST_F(StatisticsTest, MissingFile) {
    EXPECT_THROW(calculateStatistics((dir / "missing.bin").string()),
                 std::runtime_error);
}
