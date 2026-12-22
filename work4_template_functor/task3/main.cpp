#include <iostream>
#include <concepts>
#include <vector>
#include <algorithm>

template<std::integral T>
class Functor
{
private:
    T sum{};
    size_t count{};

public:
    T get_sum() const { return sum; }
    size_t get_count() const { return count; }

    void operator()(T var)
    {
        if (var % 3 == 0)
        {
            sum += var;
            count++;
        }
    }
};

int main()
{
    std::vector<int> arr{4, 1, 3, 6, 25, 54};
    Functor<int> fun{};

    std::cout << "[IN]: ";
    for(const auto& element : arr)
    {
        std::cout << element << " ";
    }
    std::cout << "\n";

    for (const auto& element : arr)
    {
        fun(element);
    }

    std::cout << "[OUT]: get_sum() = " << fun.get_sum() << std::endl;
    std::cout << "[OUT]: get_count() = " << fun.get_count() << std::endl;

    return EXIT_SUCCESS;
}
