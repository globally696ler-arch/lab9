#include <iostream>
#include <vector>
#include <algorithm>

// Функция-фильтр четных чисел (аналог генератора через возврат вектора)
std::vector<int> evenNumbers(int start, int end)
{
    std::vector<int> result;
    for (int i = start; i <= end; ++i)
    {
        if (i % 2 == 0)
        {
            result.push_back(i);
        }
    }
    return result;
}

int main()
{
    std::cout << "Even numbers from 1 to 10:\n";
    std::vector<int> evens = evenNumbers(1, 10);
    for (int x : evens)
    {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // Вариант с использованием std::copy_if (алгоритм STL, фильтрация)
    std::vector<int> all = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::vector<int> filtered;
    std::copy_if(all.begin(), all.end(), std::back_inserter(filtered),
                 [](int x)
                 { return x % 2 == 0; });

    std::cout << "Via std::copy_if: ";
    for (int x : filtered)
    {
        std::cout << x << " ";
    }
    std::cout << "\n";

    return 0;
}
