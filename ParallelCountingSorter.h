#ifndef PARALLELCOUNTINGSORTER_H
#define PARALLELCOUNTINGSORTER_H

#include "Sorter.h"
#include <vector>
#include <thread>
#include <string>

using namespace std;

class ParallelCountingSorter : public Sorter
{
public:
    void Sort(vector<int>& Array) override;

    string GetName() const override;

private:
    void CountInRange(const vector<int>& Array, vector<int>& count,
        int minVal, int start, int end);
};

#endif