// bubble_sort_example.cpp
// Demonstrates cppjoules-windows usage — measures energy
// consumed by sorting 10,000 integers with bubble sort.

#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>
#include "cppJoules.h"

template <typename RandomAccessIterator>
void bubble_sort(RandomAccessIterator begin, RandomAccessIterator end)
{
    bool swapped = true;
    while (begin != end-- && swapped) {
        swapped = false;
        for (auto i = begin; i != end; ++i) {
            if (*(i + 1) < *i) {
                std::iter_swap(i, i + 1);
                swapped = true;
            }
        }
    }
}

int main()
{
    std::vector<int> arr(10000);
    for (int i = 0; i < 10000; i++) arr[i] = i;
    std::random_shuffle(arr.begin(), arr.end());

    EnergyTracker tracker;
    tracker.start();
    bubble_sort(arr.begin(), arr.end());
    tracker.stop();
    tracker.calculate_energy();
    tracker.print_energy();

    return 0;
}