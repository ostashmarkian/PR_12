#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>                      // FILE, fopen, fread, fwrite, fclose
#include <cstring>                     // strlen
#ifdef _WIN32
#include <Windows.h>                   // забезпечення відображення кирилиці
#endif

using namespace std;

void CreateBIN(const char* fname);
void PrintBIN(const char* fname);
bool IsDigit(const char c);
int ProcessBIN(const char* fname, const char* gname);

#ifndef UNIT_TEST
int main()
{
#ifdef _WIN32                          // забезпечення відображення кирилиці:
    SetConsoleCP(1251);                // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251);          // встановлення сторінки win-cp1251 в потік виводу
#endif

    char fname[100];                   // ім'я першого файлу – рядок мови С
    cout << "Введіть ім'я файлу: ";
    cin.getline(fname, sizeof(fname));

    CreateBIN(fname);                  // сформували файл символів
    cout << "Вміст файлу \"" << fname << "\":" << endl;
    PrintBIN(fname);

    char gname[100];                   // ім'я результуючого файлу
    cout << "Введіть ім'я результуючого файлу: ";
    cin.getline(gname, sizeof(gname));

    if (ProcessBIN(fname, gname) < 0)  // переписали символи, які не є цифрами
    {
        cerr << "Помилка відкриття файлу." << endl;
        return 1;
    }
    cout << "Вміст результуючого файлу \"" << gname << "\":" << endl;
    PrintBIN(gname);

    return 0;
}
#endif

// формування файлу символів з рядків, введених з клавіатури
void CreateBIN(const char* fname)
{
    FILE* f = fopen(fname, "wb");      // відкрили файл для запису
    if (f == NULL)
    {
        cerr << "Помилка створення файлу." << endl;
        return;
    }

    char line[256];                    // введений рядок
    char answer;                       // відповідь користувача – чи продовжувати введення
    do
    {
        cout << "Введіть рядок: ";
        cin.getline(line, sizeof(line));
        fwrite(line, sizeof(char), strlen(line), f);   // записали всі символи рядка
        cout << "Продовжити? (y/n): ";
        cin >> answer;
        cin.ignore(10000, '\n');       // забрали з буфера символ кінця рядка
    } while (answer == 'y' || answer == 'Y');

    fclose(f);                         // закрили файл
}

// виведення вмісту файлу символів на екран
void PrintBIN(const char* fname)
{
    FILE* f = fopen(fname, "rb");      // відкрили файл для зчитування
    if (f == NULL)
    {
        cerr << "Помилка відкриття файлу." << endl;
        return;
    }

    char c;                            // прочитаний символ
    while (fread(&c, sizeof(char), 1, f) == 1)   // поки можна прочитати символ
        cout << c;                     // виводимо його на екран
    cout << endl;

    fclose(f);
}

// чи є символ c зображенням цифри
bool IsDigit(const char c)
{
    return c >= '0' && c <= '9';
}

// переписує з файлу fname у файл gname символи, які не є цифрами;
// повертає кількість переписаних символів, а якщо файл не вдалося відкрити – -1
int ProcessBIN(const char* fname, const char* gname)
{
    FILE* f = fopen(fname, "rb");      // відкрили перший файл для зчитування
    if (f == NULL)
        return -1;
    FILE* g = fopen(gname, "wb");      // відкрили другий файл для запису
    if (g == NULL)
    {
        fclose(f);
        return -1;
    }

    char c;                            // прочитаний символ
    int k = 0;                         // кількість переписаних символів
    while (fread(&c, sizeof(char), 1, f) == 1)   // поки можна прочитати символ
        if (!IsDigit(c))               // якщо символ – не цифра
        {
            fwrite(&c, sizeof(char), 1, g);      // записали його у файл g
            k++;
        }

    fclose(f);
    fclose(g);
    return k;
}