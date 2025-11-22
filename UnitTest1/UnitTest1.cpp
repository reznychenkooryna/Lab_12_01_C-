#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_12_01_C++/Lab_12_01_C++.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
            std::string src = "test_src.bin";
            std::string dst = "test_dst.bin";

            // 1. Створюємо тестовий файл із відомими числами
            {
                std::ofstream fout(src, std::ios::binary);
                Assert::IsTrue(fout.good(), L"Не вдалося створити файл-джерело!");

                int data[] = { 5, -2, 7, -3, -10 };
                for (int v : data)
                    fout.write(reinterpret_cast<char*>(&v), sizeof(int));
            }

            // 2. Запускаємо функцію
            processNegatives(src, dst);

            // 3. Читаємо результати
            std::ifstream fin(dst, std::ios::binary);
            Assert::IsTrue(fin.good(), L"Не вдалося відкрити файл результату!");

            int result[10];
            int count = 0;

            while (fin.read(reinterpret_cast<char*>(&result[count]), sizeof(int)))
                count++;

            // 4. Перевіряємо правильність
            // Від’ємні числа: -2, -3, -10
            // Очікувано:
            //   -2
            //   -5   (-2 + -3)
            //   -15  (-5 + -10)
            Assert::AreEqual(3, count, L"Кількість елементів помилкова!");
            Assert::AreEqual(-2, result[0], L"Помилка в елементі 1");
            Assert::AreEqual(-5, result[1], L"Помилка в елементі 2");
            Assert::AreEqual(-15, result[2], L"Помилка в елементі 3");
		}
	};
}
