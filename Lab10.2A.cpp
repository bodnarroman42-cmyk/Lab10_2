#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

// Перелік спеціальностей
enum Spec { KN, INF, ME, FI, TN };
string specStr[] = { "Комп'ютерні науки", "Інформатика", "Математика та економіка", "Фізика та інформатика", "Трудове навчання" };

// Структура студента для Рівня А
struct Student {
    string prizv;
    unsigned kurs;
    Spec spec;
    int fizyka;
    int matematyka;
    int informatyka;
};

// Прототипи функцій
void Create(Student* s, const int N);
void Print(Student* s, const int N);
void Sort(Student* s, const int N);
int* IndexSort(Student* s, const int N);
void PrintIndexSorted(Student* s, int* I, const int N);
int BinSearch(Student* s, const int N, const string prizv, const unsigned kurs, const Spec spec);
int InputInt(const string prompt, int minVal, int maxVal);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N = InputInt("Введіть кількість студентів: ", 1, 100);
    Student* s = new Student[N];

    int menuItem;
    do {
        cout << "\n================ МЕНЮ ================\n";
        cout << " [1] - введення даних з клавіатури\n";
        cout << " [2] - вивід даних на екран\n";
        cout << " [3] - фізичне впорядкування даних\n";
        cout << " [4] - індексне впорядкування та вивід\n";
        cout << " [5] - бінарний пошук студента\n";
        cout << " [0] - вихід\n";
        cout << "======================================\n";
        menuItem = InputInt("Виберіть дію: ", 0, 5);
        cout << endl;

        switch (menuItem) {
        case 1:
            Create(s, N);
            break;
        case 2:
            Print(s, N);
            break;
        case 3:
            Sort(s, N);
            cout << "Масив фізично впорядковано!\n";
            break;
        case 4: {
            int* I = IndexSort(s, N);
            PrintIndexSorted(s, I, N);
            delete[] I; // Звільняємо пам'ять після виводу
            break;
        }
        case 5: {
            cout << "УВАГА! Перед пошуком масив має бути фізично впорядкованим (пункт 3)!\n";
            unsigned kurs = InputInt("Введіть курс (1-6): ", 1, 6);
            int ispec = InputInt("Спеціальність (0 - КН, 1 - ІНФ, 2 - МЕ, 3 - ФІ, 4 - ТН): ", 0, 4);
            Spec spec = (Spec)ispec;

            cin.ignore();
            string prizv;
            cout << "Введіть прізвище: ";
            getline(cin, prizv);

            int found = BinSearch(s, N, prizv, kurs, spec);
            if (found != -1)
                cout << "Студента знайдено на позиції № " << found + 1 << endl;
            else
                cout << "Шуканого студента не знайдено.\n";
            break;
        }
        case 0:
            break;
        }
    } while (menuItem != 0);

    delete[] s;
    return 0;
}

// Функція для безпечного введення цілих чисел з контролем помилок
int InputInt(const string prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            return val;
        }
        cout << "Помилка! Введіть ціле число від " << minVal << " до " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// Формування масиву
void Create(Student* s, const int N) {
    for (int i = 0; i < N; i++) {
        cout << "Студент № " << i + 1 << ":\n";
        cin.ignore();
        cout << " Прізвище: ";
        getline(cin, s[i].prizv);
        s[i].kurs = InputInt(" Курс (1-6): ", 1, 6);
        int ispec = InputInt(" Спеціальність (0 - КН, 1 - ІНФ, 2 - МЕ, 3 - ФІ, 4 - ТН): ", 0, 4);
        s[i].spec = (Spec)ispec;
        s[i].fizyka = InputInt(" Оцінка з фізики (2-5): ", 2, 5);
        s[i].matematyka = InputInt(" Оцінка з математики (2-5): ", 2, 5);
        s[i].informatyka = InputInt(" Оцінка з інформатики (2-5): ", 2, 5);
        cout << endl;
    }
}

// Вивід таблиці
void Print(Student* s, const int N) {
    cout << "=================================================================================\n";
    cout << "| № |   Прізвище   | Курс |      Спеціальність      | Фізика | Матем. | Інформ. |\n";
    cout << "---------------------------------------------------------------------------------\n";
    for (int i = 0; i < N; i++) {
        cout << "| " << setw(1) << right << i + 1 << " "
            << "| " << setw(12) << left << s[i].prizv << " "
            << "| " << setw(4) << right << s[i].kurs << " "
            << "| " << setw(23) << left << specStr[s[i].spec] << " "
            << "| " << setw(6) << right << s[i].fizyka << " "
            << "| " << setw(6) << right << s[i].matematyka << " "
            << "| " << setw(7) << right << s[i].informatyka << " |\n";
    }
    cout << "=================================================================================\n\n";
}

// Фізичне впорядкування (Варіант 2: курс зрост. -> спец. зрост. -> прізвище спад.)
void Sort(Student* s, const int N) {
    Student tmp;
    for (int i0 = 0; i0 < N - 1; i0++) {
        for (int i1 = 0; i1 < N - i0 - 1; i1++) {
            if ((s[i1].kurs > s[i1 + 1].kurs) ||
                (s[i1].kurs == s[i1 + 1].kurs && specStr[s[i1].spec] > specStr[s[i1 + 1].spec]) ||
                (s[i1].kurs == s[i1 + 1].kurs && specStr[s[i1].spec] == specStr[s[i1 + 1].spec] && s[i1].prizv < s[i1 + 1].prizv))
            {
                tmp = s[i1];
                s[i1] = s[i1 + 1];
                s[i1 + 1] = tmp;
            }
        }
    }
}

// Індексне впорядкування (метод вставки)
int* IndexSort(Student* s, const int N) {
    int* I = new int[N];
    for (int i = 0; i < N; i++)
        I[i] = i;

    int i, j, value;
    for (i = 1; i < N; i++) {
        value = I[i];
        for (j = i - 1; j >= 0 && (
            (s[I[j]].kurs > s[value].kurs) ||
            (s[I[j]].kurs == s[value].kurs && specStr[s[I[j]].spec] > specStr[s[value].spec]) ||
            (s[I[j]].kurs == s[value].kurs && specStr[s[I[j]].spec] == specStr[s[value].spec] && s[I[j]].prizv < s[value].prizv)
            ); j--)
        {
            I[j + 1] = I[j];
        }
        I[j + 1] = value;
    }
    return I;
}

// Вивід за індексним масивом
void PrintIndexSorted(Student* s, int* I, const int N) {
    cout << "=================================================================================\n";
    cout << "| № |   Прізвище   | Курс |      Спеціальність      | Фізика | Матем. | Інформ. |\n";
    cout << "---------------------------------------------------------------------------------\n";
    for (int i = 0; i < N; i++) {
        cout << "| " << setw(1) << right << i + 1 << " "
            << "| " << setw(12) << left << s[I[i]].prizv << " "
            << "| " << setw(4) << right << s[I[i]].kurs << " "
            << "| " << setw(23) << left << specStr[s[I[i]].spec] << " "
            << "| " << setw(6) << right << s[I[i]].fizyka << " "
            << "| " << setw(6) << right << s[I[i]].matematyka << " "
            << "| " << setw(7) << right << s[I[i]].informatyka << " |\n";
    }
    cout << "=================================================================================\n\n";
}

// Бінарний пошук (враховує, що прізвища впорядковані за спаданням!)
int BinSearch(Student* s, const int N, const string prizv, const unsigned kurs, const Spec spec) {
    int L = 0, R = N - 1, m;
    do {
        m = (L + R) / 2;
        if (s[m].prizv == prizv && s[m].kurs == kurs && s[m].spec == spec)
            return m;

        // Перевіряємо, чи шуканий елемент знаходиться "правіше" від середини m
        if ((s[m].kurs < kurs) ||
            (s[m].kurs == kurs && specStr[s[m].spec] < specStr[spec]) ||
            (s[m].kurs == kurs && specStr[s[m].spec] == specStr[spec] && s[m].prizv > prizv)) // Зверніть увагу: '>' бо спадання!
        {
            L = m + 1;
        }
        else {
            R = m - 1;
        }
    } while (L <= R);
    return -1;
}