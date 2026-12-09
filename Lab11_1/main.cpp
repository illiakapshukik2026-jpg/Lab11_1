// main.cpp — головний файл проекту: Лабораторна робота № 11.1
// (варіант 6). Пошук символів у текстовому файлі
#include <iostream>
#include <string>
#include <Windows.h>            // забезпечення відображення кирилиці
#include "textfile.h"
using namespace std;

int main()
{                          // забезпечення відображення кирилиці:
    SetConsoleCP(1251);    // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251); // ... в потік виводу

    // ім'я існуючого текстового файлу t (повторюємо введення,
    // поки файл не вдасться відкрити)
    string fname = ReadFileName("Введіть ім'я текстового файлу t: ");
    while (!CanOpenFile(fname))
    {
        cout << "    Помилка! Файл \"" << fname << "\" не знайдено" << endl;
        fname = ReadFileName("Введіть ім'я текстового файлу t: ");
    }
    cout << endl;

    cout << "Вміст файлу " << fname << ":" << endl;
    PrintTXT(fname);

    if (FileHasPairSQorQS(fname))
        cout << "У файлі є пара сусідніх букв \"SQ\" або \"QS\"" << endl;
    else
        cout << "У файлі немає пари сусідніх букв \"SQ\" або \"QS\"" << endl;

    return 0;
}
