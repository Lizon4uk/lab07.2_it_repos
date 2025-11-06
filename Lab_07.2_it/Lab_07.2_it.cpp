// Lab_7_2_it.cpp
// Лука Єлизавета
// Лабораторна робота №7.2 іт
// Опрацювання багатовимірних масивів ітераційними способами.
// Варіант 17

#include <iostream>
#include <iomanip>
#include <ctime>
#include <windows.h>
using namespace std;

void create(int** a, const int k, const int n, const int Low, const int High);
void print(int** a, const int k, const int n);
void swapMaxMin(int** a, const int k, const int n);

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    wcout.imbue(locale(".UTF8"));

    srand((unsigned)time(NULL));

    int k, n;
    wcout << L"Введіть кількість рядків k = ";
    wcin >> k;
    wcout << L"Введіть кількість стовпців n = ";
    wcin >> n;

    int Low = -25, High = 25;

    // Створення матриці
    int** a = new int* [k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];

    // Формування та виведення початкової матриці
    create(a, k, n, Low, High);
    wcout << L"\nПочаткова матриця:\n";
    print(a, k, n);

    // Обробка матриці
    swapMaxMin(a, k, n);

    wcout << L"\nМодифікована матриця:\n";
    print(a, k, n);

    // Звільнення пам’яті
    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

// Функція створення матриці випадкових чисел
void create(int** a, const int k, const int n, const int Low, const int High)
{
    for (int i = 0; i < k; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

// Функція виведення матриці
void print(int** a, const int k, const int n)
{
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < n; j++)
            wcout << setw(5) << a[i][j];
        wcout << endl;
    }
    wcout << endl;
}

// Функція, яка міняє місцями max парного рядка і min попереднього непарного
void swapMaxMin(int** a, const int k, const int n)
{
    for (int i = 1; i < k; i += 2) // кожен парний рядок
    {
        int evenRow = i;      // номер парного рядка
        int oddRow = i - 1;   // номер попереднього непарного рядка

        // Пошук max числа у парному рядку
        int maxCol = 0;
        for (int j = 1; j < n; j++)
            if (a[evenRow][j] > a[evenRow][maxCol])
                maxCol = j;

        // Пошук min числа у непарному рядку
        int minCol = 0;
        for (int j = 1; j < n; j++)
            if (a[oddRow][j] < a[oddRow][minCol])
                minCol = j;

        // Обмін значень
        int temp = a[evenRow][maxCol];
        a[evenRow][maxCol] = a[oddRow][minCol];
        a[oddRow][minCol] = temp;
    }
}