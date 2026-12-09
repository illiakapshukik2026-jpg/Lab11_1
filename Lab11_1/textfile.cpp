// textfile.cpp — реалізація модуля: опрацювання текстового файлу
#include "textfile.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;

string ReadFileName(const string& prompt)
{
    string s;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, s))       // кінець введення
            exit(1);
        // є хоча б один непробільний символ
        if (s.find_first_not_of(" \t") != string::npos)
            return s;
        cout << "    Помилка! Ім'я файлу не може бути порожнім" << endl;
    }
}

bool CanOpenFile(const string& fname)
{
    ifstream fin(fname);            // спроба відкрити файл для зчитування
    return fin.is_open();
}

void PrintTXT(const string& fname)
{
    ifstream fin(fname);            // відкрили файл для зчитування
    string s;                       // прочитаний рядок
    while (getline(fin, s))         // поки можна прочитати рядок
        cout << s << endl;          // виводимо його на екран
    cout << endl;
}

bool LineHasPairSQorQS(const string& s)
{
    // сусідні букви s[i] та s[i+1]: останній індекс i = length - 2
    for (size_t i = 0; i + 1 < s.length(); i++)
        if ((s[i] == 'S' && s[i + 1] == 'Q') ||
            (s[i] == 'Q' && s[i + 1] == 'S'))
            return true;
    return false;
}

bool FileHasPairSQorQS(const string& fname)
{
    ifstream fin(fname);            // відкрили файл для зчитування
    if (!fin.is_open())
        return false;
    string s;                       // прочитаний рядок
    while (getline(fin, s))         // поки можна прочитати рядок
        if (LineHasPairSQorQS(s))   // пару знайдено -
            return true;            // подальше читання файлу не потрібне
    return false;                   // файл прочитано - пари немає
}
