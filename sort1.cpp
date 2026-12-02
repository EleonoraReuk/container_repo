#include <iostream>
#include <vector>
#include <future>
#include <algorithm>

using namespace std;

size_t findMinIndex(const vector<int>& arr, size_t start)
{
    promise<size_t> prom;
    future<size_t> fut = prom.get_future();

    auto task = async(launch::async, [&arr, start, p = move(prom)]() mutable
        {
            size_t minIndex = start;

            for (size_t i = start + 1; i < arr.size(); i++)
            {
                if (arr[i] < arr[minIndex])
                {
                    minIndex = i;
                }
            }

            p.set_value(minIndex);
        });

    size_t minIndex = fut.get();

    task.get();

    return minIndex;
}

void selectionSort(vector<int>& arr)
{
    for (size_t i = 0; i < arr.size(); i++)
    {
        size_t minIndex = findMinIndex(arr, i);

        swap(arr[i], arr[minIndex]);
    }
}

int main()
{
    vector<int> arr = { 6, 3, 8, 2, 7, 1, 5, 4 };

    selectionSort(arr);

    cout << "Отсортированный массив: ";

    for (int x : arr)
    {
        cout << x << " ";
    }

    return 0;
}
