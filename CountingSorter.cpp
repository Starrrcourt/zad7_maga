#include "CountingSorter.h"
#include <vector>
#include <algorithm>

using namespace std;

void CountingSorter::Sort(vector<int>& Array)
{
    if (Array.empty()) return;

    const size_t n = Array.size();

    // 1. Быстрый поиск min/max
    int minVal = Array[0];
    int maxVal = Array[0];

    for (size_t i = 1; i < n; i++)
    {
        if (Array[i] < minVal) minVal = Array[i];
        if (Array[i] > maxVal) maxVal = Array[i];
    }

    int range = maxVal - minVal + 1;

    // 2. Если диапазон слишком большой
    if (range > 200000 || range > (int)n * 3)
    {
        sort(Array.begin(), Array.end());
        return;
    }

    // 3. Counting Sort
    vector<int> count(range, 0);

    // Подсчет
    for (size_t i = 0; i < n; i++)
    {
        count[Array[i] - minVal]++;
    }

    // Восстановление
    int idx = 0;
    for (int i = 0; i < range; i++)
    {
        int value = i + minVal;
        int c = count[i];

        // Быстрое заполнение
        for (int j = 0; j < c; j++)
        {
            Array[idx++] = value;
        }
    }
}

string CountingSorter::GetName() const
{
    return "Counting Sort";
}