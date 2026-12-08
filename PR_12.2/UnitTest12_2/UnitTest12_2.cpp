// UnitTest12_2.cpp - unit-тести до Lab_12_2 (Visual Studio: Native Unit Test Project)
#include "pch.h"
#include "CppUnitTest.h"
#define UNIT_TEST                       // щоб не підключати main() з програми
#include "../12.2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest122
{
    TEST_CLASS(UnitTest122)
    {
        // створює студента з заданими даними
        Student MakeStudent(const char* prizv, const int kurs, const Specialnist spec,
                            const int physics, const int math, const int third)
        {
            Student s = {};
            for (int i = 0; prizv[i] != '\0'; i++)
                s.prizv[i] = prizv[i];
            s.kurs = kurs;
            s.spec = spec;
            s.physics = physics;
            s.math = math;
            s.programming = third;      // поля об'єднання займають одну пам'ять
            return s;
        }

        // записує у файл чотирьох студентів
        void MakeFile(const string& fname)
        {
            ofstream f(fname, ios::binary);
            Student a[4] = {
                MakeStudent("Ivanenko",  1, KN,  5, 5, 5),   // без трійок, сер. бал 5.00
                MakeStudent("Petrenko",  2, INF, 4, 5, 3),   // є трійка,   сер. бал 4.00
                MakeStudent("Sydorenko", 3, ME,  3, 4, 4),   // є трійка,   сер. бал 3.67
                MakeStudent("Koval",     1, FI,  5, 4, 4) }; // без трійок, сер. бал 4.33
            f.write((char*)a, sizeof(a));
        }

    public:

        TEST_METHOD(TestThirdGrade)
        {
            Assert::AreEqual(5, ThirdGrade(MakeStudent("A", 1, KN, 3, 3, 5)));
            Assert::AreEqual(2, ThirdGrade(MakeStudent("B", 1, INF, 3, 3, 2)));
            Assert::AreEqual(4, ThirdGrade(MakeStudent("C", 1, TN, 3, 3, 4)));
        }

        TEST_METHOD(TestAverageGrade)
        {
            Assert::AreEqual(4.0, AverageGrade(MakeStudent("A", 1, KN, 5, 4, 3)), 1e-9);
        }

        TEST_METHOD(TestCountNoThrees)
        {
            MakeFile("test_students.dat");
            Assert::AreEqual(2, CountNoThrees("test_students.dat"));
        }

        TEST_METHOD(TestPercentAverageBelow4)
        {   // лише Sydorenko (3.67) має середній бал менше 4 – 1 з 4
            MakeFile("test_students.dat");
            Assert::AreEqual(25.0, PercentAverageBelow4("test_students.dat"), 1e-9);
        }

        TEST_METHOD(TestEmptyFile)
        {   // порожній файл: ні студентів без трійок, ні відсотка (без ділення на нуль)
            ofstream f("test_empty.dat", ios::binary);
            f.close();
            Assert::AreEqual(0, CountNoThrees("test_empty.dat"));
            Assert::AreEqual(0.0, PercentAverageBelow4("test_empty.dat"), 1e-9);
        }
    };
}
