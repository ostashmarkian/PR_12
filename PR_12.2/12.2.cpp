#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#ifdef _WIN32
#include <Windows.h>                   // забезпечення відображення кирилиці
#endif

using namespace std;

enum Specialnist { KN, INF, ME, FI, TN };   // спеціальності

struct Student
{
    char prizv[32];                    // прізвище (у файл записуємо масив символів)
    int kurs;                          // курс
    Specialnist spec;                  // спеціальність
    int physics;                       // оцінка з фізики
    int math;                          // оцінка з математики
    union                              // третя оцінка – залежить від спеціальності
    {
        int programming;               // «Комп'ютерні науки» – програмування
        int numMethods;                // «Інформатика» – чисельні методи
        int pedagogy;                  // решта спеціальностей – педагогіка
    };
};

string SpecName(const Specialnist spec);
int ThirdGrade(const Student& s);
double AverageGrade(const Student& s);
void InputStudent(Student& s);
void CreateBIN(const string& fname);
void PrintRow(const Student& s, const int no);
void PrintBIN(const string& fname);
int CountNoThrees(const string& fname);
double PercentAverageBelow4(const string& fname);

#ifndef UNIT_TEST
int main()
{
#ifdef _WIN32                          // забезпечення відображення кирилиці:
    SetConsoleCP(1251);                // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251);          // встановлення сторінки win-cp1251 в потік виводу
#endif

    string fname;                      // ім'я файлу
    cout << "Введіть ім'я файлу: ";
    getline(cin, fname);

    CreateBIN(fname);                  // сформували файл студентів
    PrintBIN(fname);                   // вивели його у вигляді таблиці

    cout << "Кількість студентів, які вчаться без трійок: "
        << CountNoThrees(fname) << endl;
    cout << "Процент студентів із середнім балом менше 4: "
        << fixed << setprecision(2) << PercentAverageBelow4(fname) << "%" << endl;

    return 0;
}
#endif

// назва спеціальності
string SpecName(const Specialnist spec)
{
    switch (spec)
    {
    case KN:  return "Комп'ютерні науки";
    case INF: return "Інформатика";
    case ME:  return "Математика та економіка";
    case FI:  return "Фізика та інформатика";
    default:  return "Трудове навчання";
    }
}

// третя оцінка студента – те поле об'єднання, яке відповідає його спеціальності
int ThirdGrade(const Student& s)
{
    switch (s.spec)
    {
    case KN:  return s.programming;
    case INF: return s.numMethods;
    default:  return s.pedagogy;
    }
}

// середній бал студента
double AverageGrade(const Student& s)
{
    return (s.physics + s.math + ThirdGrade(s)) / 3.0;
}

// введення даних одного студента з клавіатури
void InputStudent(Student& s)
{
    int spec;                          // номер спеціальності
    cout << "  прізвище: ";
    cin >> setw(sizeof(s.prizv)) >> s.prizv;
    cout << "  курс: ";
    cin >> s.kurs;
    cout << "  спеціальність (0 - " << SpecName(KN) << ", 1 - " << SpecName(INF) << ", 2 - "
        << SpecName(ME) << ", 3 - " << SpecName(FI) << ", 4 - " << SpecName(TN) << "): ";
    cin >> spec;
    s.spec = (Specialnist)spec;
    cout << "  оцінка з фізики: ";
    cin >> s.physics;
    cout << "  оцінка з математики: ";
    cin >> s.math;
    switch (s.spec)                    // третя оцінка залежить від спеціальності
    {
    case KN:
        cout << "  оцінка з програмування: ";
        cin >> s.programming;
        break;
    case INF:
        cout << "  оцінка з чисельних методів: ";
        cin >> s.numMethods;
        break;
    default:
        cout << "  оцінка з педагогіки: ";
        cin >> s.pedagogy;
    }
}

// формування файлу студентів
void CreateBIN(const string& fname)
{
    ofstream fout(fname, ios::binary); // відкрили файл для запису
    int n;                             // кількість студентів
    cout << "Кількість студентів: ";
    cin >> n;

    Student s;
    for (int i = 1; i <= n; i++)
    {
        cout << "Студент № " << i << ":" << endl;
        InputStudent(s);
        fout.write((char*)&s, sizeof(Student));   // записали структуру у файл
    }
}

// виведення одного рядка таблиці; з трьох клітинок третьої оцінки заповнюється лише одна
void PrintRow(const Student& s, const int no)
{
    cout << "| " << setw(2) << right << no
        << " | " << setw(12) << left << s.prizv
        << " | " << setw(4) << right << s.kurs
        << " | " << setw(23) << left << SpecName(s.spec)
        << " | " << setw(6) << right << s.physics
        << " | " << setw(6) << right << s.math << " | ";
    if (s.spec == KN)
        cout << setw(8) << s.programming;
    else
        cout << setw(8) << "";
    cout << " | ";
    if (s.spec == INF)
        cout << setw(8) << s.numMethods;
    else
        cout << setw(8) << "";
    cout << " | ";
    if (s.spec != KN && s.spec != INF)
        cout << setw(8) << s.pedagogy;
    else
        cout << setw(8) << "";
    cout << " |" << endl;
}

// виведення файлу студентів у вигляді таблиці
void PrintBIN(const string& fname)
{
    ifstream fin(fname, ios::binary);  // відкрили файл для зчитування
    cout << "                                 Список студентів" << endl;
    cout << string(105, '=') << endl;
    cout << "| №  | Прізвище     | Курс | Спеціальність           | Фізика | Матем. |"
        << " Програм. | Чис.мет. | Педагог. |" << endl;
    cout << string(105, '-') << endl;

    Student s;                         // прочитаний студент
    int no = 0;                        // порядковий номер студента
    while (fin.read((char*)&s, sizeof(Student)))
        PrintRow(s, ++no);
    cout << string(105, '=') << endl;
}

// кількість студентів, які вчаться без трійок (всі оцінки – 4 або 5)
int CountNoThrees(const string& fname)
{
    ifstream fin(fname, ios::binary);  // відкрили файл для зчитування
    Student s;
    int k = 0;                         // кількість студентів без трійок
    while (fin.read((char*)&s, sizeof(Student)))
        if (s.physics >= 4 && s.math >= 4 && ThirdGrade(s) >= 4)
            k++;
    return k;
}

// процент студентів, у яких середній бал менший 4
double PercentAverageBelow4(const string& fname)
{
    ifstream fin(fname, ios::binary);  // відкрили файл для зчитування
    Student s;
    int n = 0;                         // кількість всіх студентів
    int k = 0;                         // кількість студентів із середнім балом менше 4
    while (fin.read((char*)&s, sizeof(Student)))
    {
        n++;
        if (AverageGrade(s) < 4)
            k++;
    }
    if (n == 0)
        return 0;
    return 100.0 * k / n;
}
