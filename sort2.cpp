#include <iostream>
#include <vector>
#include <future>
#include <algorithm>
#include <iterator>

using namespace std;

template <typename Iterator, typename Function>
void createTasks(
    Iterator first,
    Iterator last,
    Function& func,
    size_t blockSize,
    vector<future<void>>& tasks)
{
    auto length = distance(first, last);

    if (length <= blockSize)
    {
        tasks.push_back(async(launch::async,
            [first, last, &func]()
            {
                for_each(first, last, func);
            }));

        return;
    }

    Iterator middle = first;
    advance(middle, length / 2);

    createTasks(first, middle, func, blockSize, tasks);
    createTasks(middle, last, func, blockSize, tasks);
}

template <typename Iterator, typename Function>
void parallel_for_each(
    Iterator first,
    Iterator last,
    Function& func,
    size_t blockSize = 2)
{
    vector<future<void>> tasks;

    createTasks(first, last, func, blockSize, tasks);

    for (auto& task : tasks)
    {
        task.get();
    }
}

int main()
{
    vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7, 8 };

    auto func = [](int& x)
    {
        x *= 2;
    };

    parallel_for_each(
        numbers.begin(),
        numbers.end(),
        func
    );

    cout << "Результат: ";

    for (int x : numbers)
    {
        cout << x << " ";
    }

    return 0;
}