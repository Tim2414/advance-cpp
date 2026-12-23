#include <iostream>
#include <set>
#include <functional>

int main()
{
    size_t size{};
    std::set<int, std::greater<int>> arrInt;

    int specVar{};

    std::cout << "[IN]: " << std::endl;
    std::cin >> size;

    for (size_t count{}; count < size; count++)
    {
        std::cin >> specVar;
        arrInt.insert(specVar);
    }

    std::cout << "[OUT]: " << std::endl;

    for (const auto& varArrInt : arrInt)
    {
        std::cout << varArrInt << "\n";
    }

    return EXIT_SUCCESS;
}
