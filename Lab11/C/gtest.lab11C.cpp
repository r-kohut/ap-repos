#include <gtest/gtest.h>
#include <cstdio>
#include <string>

// Підключення вихідного файлу лабораторної роботи з перейменуванням main()
// (замініть "lab11.1.c" на фактичну назву вашого файлу з кодом)
#define main lab_main
#include "lab11C.c"
#undef main

// Допоміжна функція для створення тимчасового тестового файлу
void CreateTestFile(const char* filename, const std::string& content) {
    FILE* fout = std::fopen(filename, "w");
    if (fout != NULL) {
        std::fputs(content.c_str(), fout);
        std::fclose(fout);
    }
}

// 1. Тест на неіснуючий файл (функція має повернути -1)
TEST(ProcessTXTCTest, NonExistentFile) {
    const char* fname = "non_existent_file_12345.txt";
    std::remove(fname);
    EXPECT_EQ(ProcessTXT(fname), -1);
}

// 2. Тест на порожній файл
TEST(ProcessTXTCTest, EmptyFile) {
    const char* fname = "test_empty.txt";
    CreateTestFile(fname, "");
    EXPECT_EQ(ProcessTXT(fname), 0);
    std::remove(fname);
}

// 3. Тест на файл без жодного входження '***' (включаючи одиночні та подвійні зірочки)
TEST(ProcessTXTCTest, NoTriples) {
    const char* fname = "test_no_triples.txt";
    CreateTestFile(fname, "Hello * world **\nAnother line without triples *\n");
    EXPECT_EQ(ProcessTXT(fname), 0);
    std::remove(fname);
}

// 4. Тест на стандартні входження '***' у кількох рядках (включаючи початок і кінець)
TEST(ProcessTXTCTest, MultipleLinesAndPositions) {
    const char* fname = "test_multiple.txt";
    CreateTestFile(fname, "***start and middle *** end***\nsecond line ***\n");
    EXPECT_EQ(ProcessTXT(fname), 4);
    std::remove(fname);
}

// 5. Тест на перекриття зірочок ('****' -> 2, '*****' -> 3)
TEST(ProcessTXTCTest, OverlappingStars) {
    const char* fname = "test_overlapping.txt";
    CreateTestFile(fname, "****\n*****\n");
    EXPECT_EQ(ProcessTXT(fname), 5);
    std::remove(fname);
}

// 6. Тест на розрив послідовності зірочок символом нового рядка
TEST(ProcessTXTCTest, StarsSplitAcrossNewline) {
    const char* fname = "test_split_newline.txt";
    CreateTestFile(fname, "**\n*\n*\n**\n");
    EXPECT_EQ(ProcessTXT(fname), 0);
    std::remove(fname);
}
