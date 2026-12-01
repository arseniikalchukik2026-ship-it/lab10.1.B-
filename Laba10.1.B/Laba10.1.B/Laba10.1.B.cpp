// Лабораторна робота № 10.1
// Послідовний пошук в масиві структур (варіант 6, рівень B)
#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>               // забезпечення відображення кирилиці
using namespace std;

enum Specialty { KOMP_NAUKY, INFORMATYKA, MAT_EKONOMIKA, FIZ_INFORMATYKA, TRUDOVE };

struct Student
{
    string    prizv;               // прізвище
    int       kurs;                // курс
    Specialty spec;                // спеціальність
    int       fizyka;              // оцінка з фізики
    int       matematyka;          // оцінка з математики
    union                          // третя оцінка: яке поле "живе" – залежить від спеціальності
    {
        int programuvannya;        // для "Комп'ютерні науки"
        int chyselni_metody;       // для "Інформатика"
        int pedagogika;            // для решти спеціальностей
    };
};

int    InputInt(const string prompt, const int min, const int max);
void   Create(Student* s, const int N);
void   Print(const Student* s, const int N);
string SpecToStr(const Specialty spec);
int    ThirdGrade(const Student& st);
bool   IsNoThrees(const Student& st);
double PercentNoThrees(const Student* s, const int N);
int    FindPhysics5or4(const Student* s, const int N, int* idx);

int main()
{                             // забезпечення відображення кирилиці:
    SetConsoleCP(1251);       // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251); // встановлення сторінки win-cp1251 в потік виводу

    int N = InputInt("Введіть кількість студентів N: ", 1, 1000);

    Student* s = new Student[N];

    Create(s, N);
    Print(s, N);

    // 1. Процент студентів, які вчаться без трійок (на «відмінно» і «добре»)
    double proc = PercentNoThrees(s, N);
    cout << "Процент студентів, які вчаться без трійок: "
        << fixed << setprecision(2) << proc << "%" << endl << endl;

    // 2. Прізвища студентів, які отримали з фізики оцінки «5» або «4»
    int* idx = new int[N];            // індекси знайдених студентів
    int k = FindPhysics5or4(s, N, idx);
    cout << "Прізвища студентів, які отримали з фізики оцінки \"5\" або \"4\":" << endl;
    if (k == 0)
        cout << "   таких студентів немає" << endl;
    for (int i = 0; i < k; i++)
        cout << setw(3) << right << i + 1 << " " << s[idx[i]].prizv << endl;

    delete[] idx;
    delete[] s;
    return 0;
}

// Введення цілого числа з перевіркою діапазону [min; max]
int InputInt(const string prompt, const int min, const int max)
{
    int x;
    do
    {
        cout << prompt;
        if (!(cin >> x))
        {
            cin.clear();                   // скидаємо стан помилки потоку
            cin.ignore(10000, '\n');       // видаляємо некоректні символи
            x = min - 1;                   // змушуємо повторити введення
        }
    } while (x < min || x > max);
    return x;
}

// Формування масиву: введення даних з клавіатури
void Create(Student* s, const int N)
{
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;

        cin.get();  // очищуємо буфер клавіатури – бо залишаються символи
        cin.sync(); // "кінець рядка", які не дають ввести наступний літерний рядок

        cout << "     прізвище: "; getline(cin, s[i].prizv);
        s[i].kurs = InputInt("     курс (1-6): ", 1, 6);
        s[i].spec = (Specialty)InputInt(
            "     спеціальність (0 - комп'ютерні науки, 1 - інформатика,\n"
            "                    2 - математика та економіка,\n"
            "                    3 - фізика та інформатика, 4 - трудове навчання): ",
            0, 4);
        s[i].fizyka = InputInt("     оцінка з фізики (2-5): ", 2, 5);
        s[i].matematyka = InputInt("     оцінка з математики (2-5): ", 2, 5);

        // третя оцінка – з різних предметів залежно від спеціальності
        switch (s[i].spec)
        {
        case KOMP_NAUKY:
            s[i].programuvannya = InputInt("     оцінка з програмування (2-5): ", 2, 5);
            break;
        case INFORMATYKA:
            s[i].chyselni_metody = InputInt("     оцінка з чисельних методів (2-5): ", 2, 5);
            break;
        default:
            s[i].pedagogika = InputInt("     оцінка з педагогіки (2-5): ", 2, 5);
        }
        cout << endl;
    }
}

// Вивід масиву у вигляді таблиці
void Print(const Student* s, const int N)
{
    const string line(
        "===============================================================================================================================");
    cout << "Список студентів" << endl;
    cout << line << endl;
    cout << "| №   | Прізвище        | Курс | Спеціальність           | Фізика | Математика | Програмування | Чисельні методи | Педагогіка |"
        << endl;
    cout << line << endl;

    for (int i = 0; i < N; i++)
    {
        cout << "| " << setw(3) << right << i + 1 << " "
            << "| " << setw(15) << left << s[i].prizv
            << " | " << setw(4) << right << s[i].kurs
            << " | " << setw(23) << left << SpecToStr(s[i].spec)
            << " | " << setw(6) << right << s[i].fizyka
            << " | " << setw(10) << right << s[i].matematyka;

        // з трьох останніх клітинок заповнена лише одна – залежно від спеціальності
        cout << " | " << setw(13) << right;
        if (s[i].spec == KOMP_NAUKY) cout << s[i].programuvannya; else cout << " ";

        cout << " | " << setw(15) << right;
        if (s[i].spec == INFORMATYKA) cout << s[i].chyselni_metody; else cout << " ";

        cout << " | " << setw(10) << right;
        if (s[i].spec != KOMP_NAUKY && s[i].spec != INFORMATYKA) cout << s[i].pedagogika; else cout << " ";

        cout << " |" << endl;
    }
    cout << line << endl;
    cout << endl;
}

// Повертає назву спеціальності
string SpecToStr(const Specialty spec)
{
    switch (spec)
    {
    case KOMP_NAUKY:      return "Комп'ютерні науки";
    case INFORMATYKA:     return "Інформатика";
    case MAT_EKONOMIKA:   return "Математика та економіка";
    case FIZ_INFORMATYKA: return "Фізика та інформатика";
    case TRUDOVE:         return "Трудове навчання";
    }
    return "";
}

// Повертає третю оцінку студента (з того предмета, що відповідає його спеціальності)
int ThirdGrade(const Student& st)
{
    switch (st.spec)
    {
    case KOMP_NAUKY:  return st.programuvannya;
    case INFORMATYKA: return st.chyselni_metody;
    default:          return st.pedagogika;
    }
}

// Чи вчиться студент без трійок (усі три оцінки 4 або 5)
bool IsNoThrees(const Student& st)
{
    return st.fizyka >= 4 && st.matematyka >= 4 && ThirdGrade(st) >= 4;
}

// Послідовний пошук: процент студентів, які вчаться без трійок
double PercentNoThrees(const Student* s, const int N)
{
    int k = 0;
    for (int i = 0; i < N; i++)
        if (IsNoThrees(s[i]))
            k++;
    return 100.0 * k / N;
}

// Послідовний пошук: студенти з оцінкою «5» або «4» з фізики.
// Індекси знайдених студентів записує в idx, повертає їх кількість
int FindPhysics5or4(const Student* s, const int N, int* idx)
{
    int k = 0;
    for (int i = 0; i < N; i++)
        if (s[i].fizyka >= 4)
            idx[k++] = i;
    return k;
}