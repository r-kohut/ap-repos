#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <filesystem>
using namespace std;

string readLine(const string& prompt)
{
    string line;
    do {
        cout << prompt;
        if (!getline(cin, line))
            throw runtime_error("Введення завершено.");
    } while (line.find_first_not_of(" \t\r") == string::npos);
    return line;
}



template<class T>
T readNumber(const string& prompt, T minimum, T maximum)
{
    for (;;) {
        istringstream input(readLine(prompt));
        T value;
        char extra;
        if ((input >> value) && !(input >> extra) && value >= minimum && value <= maximum)
            return value;
        cout << "Помилка. Введіть число від " << minimum << " до " << maximum << ".\n";
    }
}



template<class T>
void writeValue(ostream& file, const T& value)
{
    if (!file.write(reinterpret_cast<const char*>(&value), sizeof(value)))
        throw runtime_error("Помилка запису.");
}



template<class T>
bool readValue(istream& file, T& value)
{
    if (file.read(reinterpret_cast<char*>(&value), sizeof(value)))
        return true;
    if (file.eof() && !file.bad() && file.gcount() == 0)
        return false;
    throw runtime_error("Помилка читання або неповний запис.");
}



void closeOutput(ofstream& file)
{
    file.close();
    if (!file) throw runtime_error("Не вдалося завершити запис.");
}




void createNumbers(const string& name, int count)
{
    ofstream file(name, ios::binary);
    if (!file) throw runtime_error("Не вдалося створити файл чисел.");
    for (int i = 0; i < count; ++i)
        writeValue(file, readNumber("Число: ", numeric_limits<double>::lowest(), numeric_limits<double>::max()));
    closeOutput(file);
}



void writeAverages(const string& source, const string& target)
{
    ifstream input(source, ios::binary);
    if (!input) throw runtime_error("Не вдалося відкрити файл чисел.");
    long double negativeMean = 0, positiveMean = 0;
    int negatives = 0, positives = 0;
    double value;
    while (readValue(input, value)) {
        if (value < 0) negativeMean += (value - negativeMean) / ++negatives;
        if (value > 0) positiveMean += (value - positiveMean) / ++positives;
    }
    ofstream output(target, ios::binary);
    if (!output) throw runtime_error("Не вдалося створити файл результатів.");
    const double undefined = numeric_limits<double>::quiet_NaN();
    writeValue(output, negatives ? static_cast<double>(negativeMean) : undefined);
    writeValue(output, positives ? static_cast<double>(positiveMean) : undefined);
    closeOutput(output);
}



void printAverages(const string& name)
{
    ifstream input(name, ios::binary);
    if (!input) throw runtime_error("Не вдалося відкрити файл результатів.");
    for (const char* label : {"Середнє від’ємних: ", "Середнє додатних: "}) {
        double mean;
        if (!readValue(input, mean)) throw runtime_error("Бракує результату.");
        cout << label;
        if (isnan(mean)) cout << "немає чисел цієї групи\n";
        else cout << mean << '\n';
    }
}



int main()
{
    try {
        string source = readLine("Назва файлу чисел: ");
        string target = readLine("Назва файлу результатів: ");
        namespace fs = std::filesystem;
        if (fs::weakly_canonical(fs::absolute(source)) == fs::weakly_canonical(fs::absolute(target)) ||
            (fs::exists(source) && fs::exists(target) && fs::equivalent(source, target)))
            throw runtime_error("Вкажіть два різні файли.");
        createNumbers(source, readNumber("Кількість чисел: ", 0, numeric_limits<int>::max()));
        writeAverages(source, target);
        printAverages(target);
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
}
