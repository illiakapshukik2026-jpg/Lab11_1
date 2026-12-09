// test.cpp — unit-тест функцій LineHasPairSQorQS та FileHasPairSQorQS
#include "textfile.h"
#include <fstream>
#include <iostream>
#include <cstdio>
using namespace std;

// створює тимчасовий текстовий файл із заданим вмістом
void MakeFile(const string& fname, const string& content)
{
    ofstream fout(fname);
    fout << content;
}

int main()
{
    int passed = 0, total = 0;

    // --- LineHasPairSQorQS ---
    ++total;
    if (LineHasPairSQorQS("SQ") && LineHasPairSQorQS("QS") &&
        LineHasPairSQorQS("My SQL server") && LineHasPairSQorQS("aQSb"))
        ++passed;
    else
        cout << "FAIL: LineHasPairSQorQS (пара є)" << endl;

    ++total;
    if (!LineHasPairSQorQS("") && !LineHasPairSQorQS("S") &&
        !LineHasPairSQorQS("S Q") && !LineHasPairSQorQS("sq qs") &&
        !LineHasPairSQorQS("SS QQ") && !LineHasPairSQorQS("SAQ"))
        ++passed;
    else
        cout << "FAIL: LineHasPairSQorQS (пари немає)" << endl;

    // --- FileHasPairSQorQS ---
    // пара "SQ" у середині файлу
    MakeFile("test_sq.txt", "Hello\nSELECT * FROM t; -- SQL\nbye\n");
    ++total;
    if (FileHasPairSQorQS("test_sq.txt"))
        ++passed;
    else
        cout << "FAIL: FileHasPairSQorQS (SQ)" << endl;

    // пара "QS" в останньому рядку файлу
    MakeFile("test_qs.txt", "abc\ndef\nQSort");
    ++total;
    if (FileHasPairSQorQS("test_qs.txt"))
        ++passed;
    else
        cout << "FAIL: FileHasPairSQorQS (QS)" << endl;

    // 'S' в кінці рядка та 'Q' на початку наступного - не сусідні букви;
    // малі літери та розділені літери - також не підходять
    MakeFile("test_no.txt", "abcS\nQdef\nsq qs\nS Q\nQ S\n");
    ++total;
    if (!FileHasPairSQorQS("test_no.txt"))
        ++passed;
    else
        cout << "FAIL: FileHasPairSQorQS (пари немає)" << endl;

    // порожній файл
    MakeFile("test_empty.txt", "");
    ++total;
    if (!FileHasPairSQorQS("test_empty.txt"))
        ++passed;
    else
        cout << "FAIL: FileHasPairSQorQS (порожній файл)" << endl;

    // неіснуючий файл
    ++total;
    if (!CanOpenFile("no_such_file.txt") &&
        !FileHasPairSQorQS("no_such_file.txt") &&
        CanOpenFile("test_sq.txt"))
        ++passed;
    else
        cout << "FAIL: неіснуючий файл" << endl;

    remove("test_sq.txt");
    remove("test_qs.txt");
    remove("test_no.txt");
    remove("test_empty.txt");

    cout << (passed == total ? "PASS " : "FAIL ")
         << passed << "/" << total << endl;
    return passed == total ? 0 : 1;
}
