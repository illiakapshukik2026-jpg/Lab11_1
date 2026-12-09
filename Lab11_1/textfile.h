// textfile.h — інтерфейс модуля: функції опрацювання текстового файлу
#pragma once
#include <string>

// вводить непорожнє ім'я файлу
std::string ReadFileName(const std::string& prompt);

// повертає true, якщо файл можна відкрити для зчитування
bool CanOpenFile(const std::string& fname);

// виводить вміст текстового файлу на екран
void PrintTXT(const std::string& fname);

// повертає true, якщо рядок s містить пару сусідніх букв "SQ" або "QS"
bool LineHasPairSQorQS(const std::string& s);

// послідовний пошук у текстовому файлі: повертає true, якщо у файлі є
// пара сусідніх букв "SQ" або "QS" (у межах одного рядка файлу);
// якщо файл відкрити неможливо - повертає false
bool FileHasPairSQorQS(const std::string& fname);
