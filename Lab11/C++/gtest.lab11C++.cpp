#include <gtest/gtest.h>
#include <fstream>
#include <cstdio>
#include <string>

// Підключення вихідного файлу лабораторної роботи з перейменуванням main()
// (замініть "lab11.1.cpp" на фактичну назву вашого файлу з кодом)
#define main lab_main
#include "lab11C++.cpp"
#undef main

// Допоміжна функція для створення тимчасового тестового файлу
void CreateTestFile(const char* filename, const std::string& content) {
    std::ofstream fout(filename);
    fout << content;
}

// 1. Тест на неіснуючий файл (функція має повернути -1)
TEST(ProcessTXTTest, NonExistentFile) {
    char fname[] = "non_existent_file_12345.txt";
    std::remove(fname);
    EXPECT_EQ(ProcessTXT(fname), -1);
}

// 2. Тест на порожній файл
TEST(ProcessTXTTest, EmptyFile) {
    char fname[] = "test_empty.txt";
    CreateTestFile(fname, "");
    EXPECT_EQ(ProcessTXT(fname), 0);
    std::remove(fname);
}

// 3. Тест на файл без жодного входження '***' (включаючи одиночні та подвійні зірочки)
TEST(ProcessTXTTest, NoTriples) {
    char fname[] = "test_no_triples.txt";
    CreateTestFile(fname, "Hello * world **\nAnother line without triples *\n");
    EXPECT_EQ(ProcessTXT(fname), 0);
    std::remove(fname);
}

// 4. Тест на стандартні входження '***' у кількох рядках (включаючи початок і кінець рядка)
TEST(ProcessTXTTest, MultipleLinesAndPositions) {
    char fname[] = "test_multiple.txt";
    CreateTestFile(fname, "***start and middle *** end***\nsecond line ***\n");
    EXPECT_EQ(ProcessTXT(fname), 4);
    std::remove(fname);
}

// 5. Тест на перекриття зірочок (наприклад, '****' містить дві трійки, '*****' — три)
TEST(ProcessTXTTest, OverlappingStars) {
    char fname[] = "test_overlapping.txt";
    CreateTestFile(fname, "****\n*****\n");
    EXPECT_EQ(ProcessTXT(fname), 5);
    std::remove(fname);
}
