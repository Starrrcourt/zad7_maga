#ifndef SORTER_H
#define SORTER_H

#include <vector>
#include <string>

using namespace std;

class Sorter
{
public:
    virtual ~Sorter() {}

    virtual void Sort(vector<int>& Array) = 0;

    virtual string GetName() const = 0;
};

#endif