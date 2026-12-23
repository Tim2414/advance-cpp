#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <vector>

int main()
{
    std::string strIn{"Hello world!!"};
    std::unordered_map<char, int> counterSymb;

    std::cout << "[IN]: " << strIn << std::endl;

    for (size_t i = 0; i < strIn.length(); i++)
    {
        counterSymb[strIn[i]]++;
    }

    std::vector<std::pair<char, int>> symbSort(counterSymb.begin(), counterSymb.end());

    std::sort(symbSort.begin(), symbSort.end(),
    [](const std::pair<char, int>& var1, const std::pair<char, int>& var2)
    {
        return var1.second > var2.second;
    });

    std::cout << "[OUT]: " << std::endl;

    for (const auto& vecSortVar : symbSort)
    {
        std::cout << vecSortVar.first << ": " << vecSortVar.second << "\n";
    }

    return EXIT_SUCCESS;
}
