#include "ParallelCountingSorter.h"
#include <thread>
#include <algorithm>
#include <iostream>
#include <cstring>  // для memcpy

using namespace std;

void ParallelCountingSorter::Sort(vector<int>& Array)
{
    if (Array.empty()) return;

    const size_t n = Array.size();

    // 1. Быстрый поиск min/max
    int minVal = Array[0];
    int maxVal = Array[0];

    // Развернутый цикл для скорости
    for (size_t i = 1; i < n; i += 4)
    {
        if (i < n && Array[i] < minVal) minVal = Array[i];
        if (i < n && Array[i] > maxVal) maxVal = Array[i];

        if (i + 1 < n && Array[i + 1] < minVal) minVal = Array[i + 1];
        if (i + 1 < n && Array[i + 1] > maxVal) maxVal = Array[i + 1];

        if (i + 2 < n && Array[i + 2] < minVal) minVal = Array[i + 2];
        if (i + 2 < n && Array[i + 2] > maxVal) maxVal = Array[i + 2];

        if (i + 3 < n && Array[i + 3] < minVal) minVal = Array[i + 3];
        if (i + 3 < n && Array[i + 3] > maxVal) maxVal = Array[i + 3];
    }

    int range = maxVal - minVal + 1;

    // 2. Если диапазон слишком большой, используем std::sort
    if (range > 200000 || range > (int)n * 3)
    {
        // Быстрая параллельная сортировка
        thread t([&]()
            {
                sort(Array.begin(), Array.begin() + n / 2);
            });

        sort(Array.begin() + n / 2, Array.end());
        t.join();

        inplace_merge(Array.begin(), Array.begin() + n / 2, Array.end());
        return;
    }

    // 3. Counting Sort с 2 потоками (оптимально)

    // 3.1 Подготовка счетчиков
    vector<int> count(range, 0);

    // 3.2 Параллельный подсчет - РАЗДЕЛЬНЫЕ участки памяти для потоков
    const int NUM_THREADS = 2;
    vector<thread> threads;
    vector<vector<int>> partialCounts(NUM_THREADS, vector<int>(range, 0));

    int chunkSize = n / NUM_THREADS;

    for (int t = 0; t < NUM_THREADS; t++)
    {
        int start = t * chunkSize;
        int end = (t == NUM_THREADS - 1) ? n : start + chunkSize;

        threads.emplace_back([&, t, start, end, minVal]()
            {
                auto& localCount = partialCounts[t];

                for (int i = start; i < end; i++)
                {
                    localCount[Array[i] - minVal]++;
                }
            });
    }

    for (auto& t : threads)
    {
        t.join();
    }

    // 3.3 Суммируем результаты (последовательно, это быстро)
    for (int t = 0; t < NUM_THREADS; t++)
    {
        for (int i = 0; i < range; i++)
        {
            count[i] += partialCounts[t][i];
        }
    }

    // 4. Вычисляем префиксные суммы (позиции)
    vector<int> positions(range);
    int total = 0;
    for (int i = 0; i < range; i++)
    {
        positions[i] = total;
        total += count[i];
    }

    // 5. Параллельное заполнение результата
    vector<int> result(n);
    threads.clear();

    // Делим диапазон значений между потоками
    int valuesPerThread = range / NUM_THREADS;

    for (int t = 0; t < NUM_THREADS; t++)
    {
        int startVal = t * valuesPerThread;
        int endVal = (t == NUM_THREADS - 1) ? range : startVal + valuesPerThread;
        int startPos = positions[startVal];

        threads.emplace_back([&, startVal, endVal, startPos, minVal]()
            {
                int pos = startPos;

                for (int val = startVal; val < endVal; val++)
                {
                    int value = val + minVal;
                    int c = count[val];

                    // Быстрое заполнение
                    for (int j = 0; j < c; j++)
                    {
                        result[pos++] = value;
                    }
                }
            });
    }

    for (auto& t : threads)
    {
        t.join();
    }

    // 6. Копируем результат
    Array = move(result);
}

string ParallelCountingSorter::GetName() const
{
    return "Parallel Counting Sort";
}