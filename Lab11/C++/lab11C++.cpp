#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int ProcessTXT(char* fname)
{
    ifstream fin (fname);
    if(!fin)
        return -1;
    string s;
    int k = 0;
    while ( getline (fin, s ))
     {
        for (size_t i = 0 ; i + 2 < s.length(); i++)
        {
            if (s[i] == '*' && s[i+1] == '*' && s[i+2] == '*')
                k++;
        }
     }

    return k;
}


int main()
{
    char  fname[] = "input.txt";
    int result = ProcessTXT(fname);
    if (result == -1)
        cout << "Не вдалось відкрити файл" << endl;
     else if (result == 0)
        cout << "Не знайдено входжень '***' у файлі" << endl;
    else
        cout << "Кількість входжень '***' у файлі: " << result << endl;

return 0;
}