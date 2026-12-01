// Unit-тест до лабораторної роботи № 10.1 (рівень В, варіант 6)
// Тестується функція PercentNoThrees, яка повертає результат (double)
// і працює з об'єднанням (третя оцінка залежить від спеціальності)
#include "pch.h"
#include "CppUnitTest.h"
#include "C:\Users\Arseniy\Desktop\Project6\Laba10.1.B\Laba10.1.B\Laba10.1.B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest10_1_B
{
    TEST_CLASS(UnitTest10_1_B)
    {
    public:

        // створює студента; третя оцінка записується в те поле об'єднання,
        // яке відповідає спеціальності
        static Student Make(const string prizv, const Specialty spec,
            const int f, const int m, const int third)
        {
            Student st;
            st.prizv = prizv;
            st.kurs = 1;
            st.spec = spec;
            st.fizyka = f;
            st.matematyka = m;
            switch (spec)
            {
            case KOMP_NAUKY:  st.programuvannya = third;  break;
            case INFORMATYKA: st.chyselni_metody = third; break;
            default:          st.pedagogika = third;
            }
            return st;
        }

        // два студенти з чотирьох вчаться без трійок – очікуємо 50 %
        TEST_METHOD(TestPercentNoThreesMixed)
        {
            const int N = 4;
            Student s[N];
            s[0] = Make("Ivanenko", KOMP_NAUKY, 5, 5, 5);      // так
            s[1] = Make("Petrenko", INFORMATYKA, 4, 4, 3);     // ні (трійка з чисельних методів)
            s[2] = Make("Shevchenko", TRUDOVE, 4, 5, 4);       // так
            s[3] = Make("Bondar", MAT_EKONOMIKA, 3, 5, 5);     // ні (трійка з фізики)

            double expected = 50.0;
            double actual = PercentNoThrees(s, N);

            Assert::AreEqual(expected, actual, 1e-9);
        }

        // усі студенти вчаться без трійок – очікуємо 100 %
        TEST_METHOD(TestPercentNoThreesAll)
        {
            const int N = 3;
            Student s[N];
            s[0] = Make("Ivanenko", KOMP_NAUKY, 5, 5, 5);
            s[1] = Make("Petrenko", INFORMATYKA, 4, 5, 4);
            s[2] = Make("Shevchenko", FIZ_INFORMATYKA, 5, 4, 5);

            Assert::AreEqual(100.0, PercentNoThrees(s, N), 1e-9);
        }

        // трійка лише в третій оцінці (з об'єднання) – очікуємо 0 %
        TEST_METHOD(TestPercentNoThreesOnlyThirdGradeBad)
        {
            const int N = 2;
            Student s[N];
            s[0] = Make("Ivanenko", INFORMATYKA, 5, 5, 3);
            s[1] = Make("Petrenko", KOMP_NAUKY, 5, 5, 3);

            Assert::AreEqual(0.0, PercentNoThrees(s, N), 1e-9);
        }
    };
}