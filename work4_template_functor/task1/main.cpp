#include <iostream>
#include <vector>

template<typename T>
T functionSquaring(T var)
{
    return var * var;
}

template<typename T>
void functionSquaring(std::vector<T>& vec)
{
    for (auto& elementVec : vec)
    {
       elementVec *= elementVec;
    }
}

int main()
{
    int var{5};
    std::vector<int> arr{2, 3, 4};

    std::cout << "[IN]: " << var << std::endl;
    std::cout << "[OUT]: " << functionSquaring(var) << std::endl;

    std::cout << "[IN]: ";
    for (const auto& element : arr)
    {
        std::cout << element << " ";
    }
    std::cout << "\n";

   functionSquaring(arr);

    std::cout << "[OUT]: ";
    for (const auto& element : arr)
    {
        std::cout << element << " ";
    }
    std::cout << "\n";

    return EXIT_SUCCESS;
}
