// UnitTest12_1_C.cpp - unit-тести до Lab_12_1_C (Visual Studio: Native Unit Test Project)
#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#pragma warning(disable : 4996)         // fopen та ін. – функції мови С
#define UNIT_TEST                       // щоб не підключати main() з програми
#include "../12.1C.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest121C
{
    TEST_CLASS(UnitTest121C)
    {
        // створює бінарний файл символів із заданим вмістом
        void MakeFile(const char* fname, const char* text)
        {
            FILE* f = fopen(fname, "wb");
            fwrite(text, sizeof(char), strlen(text), f);
            fclose(f);
        }

        // читає весь вміст бінарного файлу символів у рядок
        string ReadFile(const char* fname)
        {
            string result;
            FILE* f = fopen(fname, "rb");
            char c;
            while (fread(&c, sizeof(char), 1, f) == 1)
                result += c;
            fclose(f);
            return result;
        }

    public:

        TEST_METHOD(TestIsDigit)
        {
            Assert::IsTrue(IsDigit('0'));
            Assert::IsTrue(IsDigit('9'));
            Assert::IsFalse(IsDigit('a'));
            Assert::IsFalse(IsDigit(' '));
        }

        TEST_METHOD(TestProcessBIN)
        {   // 3 цифри мають бути відкинуті
            MakeFile("in_test.dat", "a1b2 c3!");
            Assert::AreEqual(5, ProcessBIN("in_test.dat", "out_test.dat"));
            Assert::AreEqual(string("ab c!"), ReadFile("out_test.dat"));
        }

        TEST_METHOD(TestNoDigits)
        {   // у файлі немає цифр – переписується все
            MakeFile("in_test.dat", "abc");
            Assert::AreEqual(3, ProcessBIN("in_test.dat", "out_test.dat"));
            Assert::AreEqual(string("abc"), ReadFile("out_test.dat"));
        }

        TEST_METHOD(TestOnlyDigits)
        {   // у файлі лише цифри – результуючий файл порожній
            MakeFile("in_test.dat", "12345");
            Assert::AreEqual(0, ProcessBIN("in_test.dat", "out_test.dat"));
            Assert::AreEqual(string(""), ReadFile("out_test.dat"));
        }

        TEST_METHOD(TestFileNotFound)
        {   // вхідного файлу не існує
            remove("no_such_file.dat");
            Assert::AreEqual(-1, ProcessBIN("no_such_file.dat", "out_test.dat"));
        }
    };
}