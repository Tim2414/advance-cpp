#include <iostream>
#include <vector>
#include <algorithm>
#include <concepts>
#include <cstdlib>
#include <deque>
#include <list>
#include <set>
#include <array>

template<typename T>
concept ConceptForContainer = requires(T& contArr)
{
    std::ranges::sort(contArr);
    std::ranges::unique(contArr); // dli yvnosti trebovania
    contArr.erase(
        std::ranges::unique(contArr).begin(),
        std::ranges::unique(contArr).end()
    );
};

template<ConceptForContainer T>
void functionDelete (T& cont)
{
    std::ranges::sort(cont);
    const auto result = std::ranges::unique(cont);
    cont.erase(result.begin(), result.end());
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
