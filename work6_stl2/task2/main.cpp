#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <set>
#include <list>

template<typename T, template<typename...> typename contT>
void printContainer(const contT<T>& cont)
{
    std::for_each(cont.begin(), cont.end(), [](const auto& var){ std::cout << var << " "; });
}

int main()
{
    std::vector<int> vec1{1, 1, 2, 3, 4, 5, 6};
    std::list<int> list1{66, 6, 777, 88};
    std::set<int> set1{1, 4, 5, 6};

    printContainer(vec1);
    std::cout << "\n";

    printContainer(list1);
    std::cout << "\n";

    printContainer(set1);
    std::cout << "\n";

    return EXIT_SUCCESS;
}
