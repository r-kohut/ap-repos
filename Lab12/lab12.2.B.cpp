#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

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
#include <algorithm>
#include <cstring>

enum class Specialty { ComputerScience, Informatics, MathEconomics, PhysicsInformatics, Labor };

union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    char surname[96];
    int course;
    Specialty specialty;
    int physics;
    int math;
    ThirdGrade third;
};

string specialtyName(Specialty specialty)
{
    const char* names[] = {"Комп’ютерні науки", "Інформатика", "Математика та економіка",
                           "Фізика та інформатика", "Трудове навчання"};
    return names[static_cast<int>(specialty)];
}

int thirdGrade(const Student& s)
{
    switch (s.specialty) {
        case Specialty::ComputerScience: return s.third.programming;
        case Specialty::Informatics: return s.third.numericalMethods;
        default: return s.third.pedagogy;
    }
}

Student inputStudent()
{
    Student s{};
    string surname = readLine("Прізвище: ");
    while (surname.size() >= sizeof(s.surname))
        surname = readLine("Прізвище задовге. Введіть ще раз: ");
    strcpy(s.surname, surname.c_str());
    s.course = readNumber("Курс (1–6): ", 1, 6);
    for (int i = 0; i < 5; ++i)
        cout << i + 1 << ". " << specialtyName(static_cast<Specialty>(i)) << '\n';
    s.specialty = static_cast<Specialty>(readNumber("Спеціальність: ", 1, 5) - 1);
    s.physics = readNumber("Фізика (1–5): ", 1, 5);
    s.math = readNumber("Математика (1–5): ", 1, 5);
    switch (s.specialty) {
        case Specialty::ComputerScience:
            s.third.programming = readNumber("Програмування (1–5): ", 1, 5);
            break;
        case Specialty::Informatics:
            s.third.numericalMethods = readNumber("Чисельні методи (1–5): ", 1, 5);
            break;
        default:
            s.third.pedagogy = readNumber("Педагогіка (1–5): ", 1, 5);
    }
    return s;
}

void createStudents(const string& name, int count)
{
    ofstream file(name, ios::binary);
    if (!file) throw runtime_error("Не вдалося створити файл студентів.");
    for (int i = 0; i < count; ++i) {
        cout << "\nСтудент № " << i + 1 << '\n';
        writeValue(file, inputStudent());
    }
    closeOutput(file);
}

void printHeader()
{
    cout << "\nСписок студентів\n№ | Прізвище | Курс | Спеціальність | Фізика | Математика"
            " | Програмування | Чисельні методи | Педагогіка\n";
}

void printRow(int number, const Student& s)
{
    string grade = to_string(thirdGrade(s));
    cout << number << " | " << s.surname << " | " << s.course << " | " << specialtyName(s.specialty)
         << " | " << s.physics << " | " << s.math << " | "
         << (s.specialty == Specialty::ComputerScience ? grade : "") << " | "
         << (s.specialty == Specialty::Informatics ? grade : "") << " | "
         << (s.specialty > Specialty::Informatics ? grade : "") << '\n';
}

void printStudents(const string& name)
{
    ifstream file(name, ios::binary);
    if (!file) throw runtime_error("Не вдалося відкрити файл студентів.");
    printHeader();
    Student s{};
    int number = 0;
    while (readValue(file, s)) printRow(++number, s);
}

int gradeSum(const Student& s)
{
    return s.physics + s.math + thirdGrade(s);
}

struct Statistics {
    int count = 0;
    int highestSum = 0;
    int goodPhysics = 0;
};

Statistics calculateStatistics(const string& name)
{
    ifstream file(name, ios::binary);
    if (!file) throw runtime_error("Не вдалося відкрити файл студентів.");
    Statistics result;
    Student s{};
    while (readValue(file, s)) {
        ++result.count;
        result.highestSum = max(result.highestSum, gradeSum(s));
        if (s.physics == 4 || s.physics == 5) ++result.goodPhysics;
    }
    return result;
}

int main()
{
    try {
        string name = readLine("Назва файлу студентів: ");
        createStudents(name, readNumber("Кількість студентів: ", 0, numeric_limits<int>::max()));
        printStudents(name);
        Statistics stats = calculateStatistics(name);
        if (stats.count == 0) cout << "Файл порожній.\n";
        else cout << fixed << setprecision(2)
                  << "Найбільший середній бал: " << stats.highestSum / 3.0 << '\n'
                  << "Студенти з 4 або 5 з фізики: " << 100.0 * stats.goodPhysics / stats.count << "%\n";
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
}
