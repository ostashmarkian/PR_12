#include <iostream>
#include <fstream>
#include <string>
#ifdef _WIN32
#include <Windows.h>                   // забезпечення відображення кирилиці
#endif

using namespace std;

void CreateBIN(const string& fname);
void PrintBIN(const string& fname);
bool IsDigit(const char c);
int ProcessBIN(const string& fname, const string& gname);

#ifndef UNIT_TEST
int main()
{
#ifdef _WIN32                          // забезпечення відображення кирилиці:
    SetConsoleCP(1251);                // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251);          // встановлення сторінки win-cp1251 в потік виводу
#endif

    string fname;                      // ім'я першого файлу – рядок мови С++
    cout << "Введіть ім'я файлу: ";
    getline(cin, fname);

    CreateBIN(fname);                  // сформували файл символів
    cout << "Вміст файлу \"" << fname << "\":" << endl;
    PrintBIN(fname);

    string gname;                      // ім'я результуючого файлу
    cout << "Введіть ім'я результуючого файлу: ";
    getline(cin, gname);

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
void CreateBIN(const string& fname)
{
    ofstream fout(fname, ios::binary); // відкрили файл для запису
    if (!fout)
    {
        cerr << "Помилка створення файлу." << endl;
        return;
    }

    string s;                          // введений рядок
    char answer;                       // відповідь користувача – чи продовжувати введення
    do
    {
        cout << "Введіть рядок: ";
        getline(cin, s);
        for (unsigned i = 0; i < s.length(); i++)   // скануємо введений рядок
            fout.write((char*)&s[i], sizeof(char)); // записали символ у файл
        cout << "Продовжити? (y/n): ";
        cin >> answer;
        cin.ignore(10000, '\n');       // забрали з буфера символ кінця рядка
    } while (answer == 'y' || answer == 'Y');
}                                      // файл закриється автоматично

// виведення вмісту файлу символів на екран
void PrintBIN(const string& fname)
{
    ifstream fin(fname, ios::binary);  // відкрили файл для зчитування
    if (!fin)
    {
        cerr << "Помилка відкриття файлу." << endl;
        return;
    }

    char c;                            // прочитаний символ
    while (fin.read((char*)&c, sizeof(char)))   // поки можна прочитати символ
        cout << c;                     // виводимо його на екран
    cout << endl;
}

// чи є символ c зображенням цифри
bool IsDigit(const char c)
{
    return c >= '0' && c <= '9';
}

// переписує з файлу fname у файл gname символи, які не є цифрами;
// повертає кількість переписаних символів, а якщо файл не вдалося відкрити – -1
int ProcessBIN(const string& fname, const string& gname)
{
    ifstream f(fname, ios::binary);    // відкрили перший файл для зчитування
    ofstream g(gname, ios::binary);    // відкрили другий файл для запису
    if (!f || !g)
        return -1;

    char c;                            // прочитаний символ
    int k = 0;                         // кількість переписаних символів
    while (f.read((char*)&c, sizeof(char)))      // поки можна прочитати символ
        if (!IsDigit(c))               // якщо символ – не цифра
        {
            g.write((char*)&c, sizeof(char));    // записали його у файл g
            k++;
        }

    return k;
}
