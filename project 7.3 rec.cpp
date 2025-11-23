// Lab_7_2_1_variant12.cpp
// Романчук Артем
// Лабораторна №7.2 — Ітераційний спосіб
// Варіант 12
// Завдання: знайти найменший із максимальних елементів по непарних стовпцях матриці (k × n)

#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

void Create(int** a, int k, int n, int Low, int High)
{
    for (int i = 0; i < k; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

void Print(int** a, int k, int n)
{
    cout << endl;
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < n; j++)
            cout << setw(5) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

int MaxInColumn(int** a, int k, int col)
{
    int max = a[0][col];
    for (int i = 1; i < k; i++)
        if (a[i][col] > max)
            max = a[i][col];
    return max;
}

bool SearchMinOfMaxOddCols(int** a, int k, int n, int& result)
{
    bool found = false;

    for (int j = 0; j < n; j += 2)  
    {
        int max_val = MaxInColumn(a, k, j);

        if (!found || max_val < result)
        {
            result = max_val;
            found = true;
        }
    }

    return found;
}

int main()
{
    srand((unsigned)time(NULL));

    int k, n;
    cout << "k = "; cin >> k;
    cout << "n = "; cin >> n;

    int Low = -20, High = 50;

    int** a = new int* [k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];

    Create(a, k, n, Low, High);
    Print(a, k, n);

    int answer;
    if (SearchMinOfMaxOddCols(a, k, n, answer))
        cout << "min of max odd columns = " << answer << endl;
    else
        cout << "no odd columns!" << endl;

    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}
