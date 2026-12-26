#include <iostream>
#include <vector>
#include <algorithm>
#include <concepts>
#include <cstdlib>

template<typename T>
concept ConceptForContainer = requires(T& contArr)
{
    contArr.begin();
    contArr.end();
    contArr.erase(contArr.begin(), contArr.end());
    std::unique(contArr.begin(), contArr.end());
};

template<ConceptForContainer T>
void functionDelete (T& cont)
{
    std::sort(cont.begin(), cont.end());
    const auto it = std::unique(cont.begin(), cont.end());
    cont.erase(it, cont.end());
}

int main()
{
    std::vector<int> arr1{1, 4, 4, 4, 6, 888, 2, 10, 6, 5};

    std::for_each(arr1.begin(), arr1.end(), [](int var){
         std::cout << var << " ";
        });
    std::cout << "\n";

    functionDelete(arr1);

    std::for_each(arr1.begin(), arr1.end(), [](int var){
         std::cout << var << " ";
        });

    return EXIT_SUCCESS;
}
