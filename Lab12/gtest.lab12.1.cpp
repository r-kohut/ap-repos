#include <gtest/gtest.h>
#include <cstdlib>
#include <filesystem>

#define main lab_main
#include "lab12.1.cpp"
#undef main

class AveragesTest : public ::testing::Test {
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

    void check(std::initializer_list<double> numbers, double neg, double pos) {
        auto source = (dir / "numbers.bin").string();
        auto target = (dir / "result.bin").string();
        std::ofstream out(source, std::ios::binary);
        for (double x : numbers) writeValue(out, x);
        closeOutput(out);
        writeAverages(source, target);
        std::ifstream in(target, std::ios::binary);
        for (double expected : {neg, pos}) {
            double actual;
            ASSERT_TRUE(readValue(in, actual));
            if (std::isnan(expected)) EXPECT_TRUE(std::isnan(actual));
            else EXPECT_DOUBLE_EQ(actual, expected);
        }
        double extra;
        EXPECT_FALSE(readValue(in, extra));
    }
};

TEST_F(AveragesTest, MixedSignsAndZero) {
    check({-4, -2, 0, 3, 9}, -3, 6);
}

TEST_F(AveragesTest, OnlyPositive) {
    check({2, 5}, NAN, 3.5);
}

TEST_F(AveragesTest, EmptyFile) {
    check({}, NAN, NAN);
}
