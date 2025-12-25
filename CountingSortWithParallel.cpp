#include <iostream>
#include <chrono>
#include <vector>
#include <random>
#include <algorithm>
#include <windows.h>
#include "CountingSorter.h"
#include "ParallelCountingSorter.h"

using namespace std;
using namespace chrono;

void InitRandom(vector<int>& arr)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 100000);

    for (size_t i = 0; i < arr.size(); i++)
    {
        arr[i] = dist(gen);
    }
}

// Проверка сортировки с выводом первой ошибки
bool CheckSortedWithDetails(const vector<int>& arr, const string& name)
{
    for (size_t i = 1; i < arr.size(); i++)
    {
        if (arr[i] < arr[i - 1])
        {
            cout << "ОШИБКА в " << name << " на позиции " << i
                << ": " << arr[i - 1] << " > " << arr[i] << endl;

            // Выводим контекст ошибки
            int start = max(0, (int)i - 5);
            int end = min((int)arr.size(), (int)i + 5);

            cout << "Контекст: ";
            for (int j = start; j < end; j++)
            {
                if (j == i - 1) cout << "[" << arr[j] << "] ";
                else if (j == i) cout << ">" << arr[j] << "< ";
                else cout << arr[j] << " ";
            }
            cout << endl;

            return false;
        }
    }
    return true;
}

// Проверка что оба массива содержат одинаковые мультимножества
bool CheckSameElements(const vector<int>& a, const vector<int>& b, const string& name)
{
    if (a.size() != b.size())
    {
        cout << "Разные размеры в " << name << ": "
            << a.size() << " != " << b.size() << endl;
        return false;
    }

    vector<int> sortedA = a;
    vector<int> sortedB = b;

    sort(sortedA.begin(), sortedA.end());
    sort(sortedB.begin(), sortedB.end());

    for (size_t i = 0; i < sortedA.size(); i++)
    {
        if (sortedA[i] != sortedB[i])
        {
            cout << "Разные элементы в " << name << " на позиции " << i
                << ": " << sortedA[i] << " != " << sortedB[i] << endl;
            return false;
        }
    }

    return true;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const int SIZE = 100000;
    cout << "=== Тест на " << SIZE << " случайных элементах ===" << endl << endl;

    // Подготовка
    vector<int> baseArray(SIZE);
    InitRandom(baseArray);

    // Сохраняем копию для проверки
    vector<int> original = baseArray;

    // Тест 1: Простая сортировка
    {
        vector<int> arr = baseArray;
        CountingSorter sorter;

        auto start = steady_clock::now();
        sorter.Sort(arr);
        auto end = steady_clock::now();

        auto time = duration_cast<microseconds>(end - start).count();
        cout << "1. Counting Sort: " << time << " mcs";

        if (!CheckSortedWithDetails(arr, "Counting Sort"))
        {
            cout << " [ОШИБКА сортировки!]";
        }
        else if (!CheckSameElements(original, arr, "Counting Sort"))
        {
            cout << " [ОШИБКА: потеряны/добавлены элементы!]";
        }
        cout << endl;
    }

    cout << endl;

    // Тест 2-5: Параллельная сортировка (4 запуска)
    for (int testNum = 1; testNum <= 4; testNum++)
    {
        vector<int> arr = baseArray;
        ParallelCountingSorter sorter;

        auto start = steady_clock::now();
        sorter.Sort(arr);
        auto end = steady_clock::now();

        auto time = duration_cast<microseconds>(end - start).count();
        cout << testNum + 1 << ". Parallel Counting Sort: " << time << " mcs";

        if (!CheckSortedWithDetails(arr, "Parallel #" + to_string(testNum)))
        {
            cout << " [ОШИБКА сортировки!]";
        }
        else if (!CheckSameElements(original, arr, "Parallel #" + to_string(testNum)))
        {
            cout << " [ОШИБКА: потеряны/добавлены элементы!]";
        }
        cout << endl;
    }

    // Тест производительности с оптимизациями
    cout << "\n=== Тест с оптимизациями компиляции ===" << endl;

    vector<int> arr = baseArray;
    ParallelCountingSorter sorter;

    auto start = steady_clock::now();
    sorter.Sort(arr);
    auto end = steady_clock::now();

    auto time = duration_cast<microseconds>(end - start).count();
    cout << "Оптимизированная версия: " << time << " mcs" << endl;

    return 0;
}