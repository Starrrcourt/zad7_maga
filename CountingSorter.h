#ifndef COUNTINGSORTER_H
#define COUNTINGSORTER_H

#include "Sorter.h"
#include <vector>
#include <string>

using namespace std;

class CountingSorter : public Sorter
{
public:
    void Sort(vector<int>& Array) override;

    string GetName() const override;

private:
    const int MAX_VALUE = 1000000; // Максимальное значение в массиве
};

#endif