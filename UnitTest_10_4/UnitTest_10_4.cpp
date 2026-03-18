#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_10_4/Lab_10_4.cpp" 
#include <fstream>
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

// Оголошуємо прототип
bool IsProductInFile(const string& filename, const string& targetName);

namespace UnitTest104
{
    TEST_CLASS(UnitTest104)
    {
    public:
        TEST_METHOD(TestProductExists)
        {
            string testFile = "test_f3.txt";
            ofstream fout(testFile);
            fout << "Молоко 10 35.5\n";
            fout.close();

            bool result = IsProductInFile(testFile, "Молоко");
            Assert::IsTrue(result);
        }

        TEST_METHOD(TestProductNotExists)
        {
            string testFile = "test_f3.txt";
            ofstream fout(testFile);
            fout << "Молоко 10 35.5\n";
            fout.close();

            bool result = IsProductInFile(testFile, "Хліб");
            Assert::IsFalse(result);
        }
    };
}