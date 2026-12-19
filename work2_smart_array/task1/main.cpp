#include <iostream>
#include <stdexcept>
#include <cstddef>
#include <cstdlib>

class smart_array
{
private:
    size_t size{};
    size_t capacity{};
    int* arr{nullptr};
public:
    explicit smart_array(size_t sizeArray) : capacity{sizeArray}
    {
        if (sizeArray == 0)
        {
            throw std::invalid_argument("Invalid array size!");
        }

        arr = new int[capacity]{};
    }

    ~smart_array()
    {
        delete[] arr;
    }

    smart_array(const smart_array&) = delete;
    smart_array& operator=(const smart_array&) = delete;

    int get_element(size_t var) const
    {
        if (var >= size )
        {
            throw std::out_of_range("Invalid element index!");
        }

        return arr[var];
    }

    const int& operator[](size_t var) const
    {
        if (var >= size )
        {
            throw std::out_of_range("Invalid element index!");
        }

        return arr[var];
    }

    int& operator[](size_t var)
    {
        if (var >= size )
        {
            throw std::out_of_range("Invalid element index!");
        }

        return arr[var];
    }

    void add_element(int var)
    {
        if(size >= capacity)
        {
            int* arrNew = new int[capacity * 2];

            for(size_t index{}; index < size; index++)
            {
                arrNew[index] = arr[index];
            }

            delete[] arr;
            arr = arrNew;

            capacity *= 2;
        }

        arr[size] = var;
        size++;
    }
};

int main()
{
    try
    {
        smart_array arr(5);
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);
        arr.add_element(14);
        arr.add_element(15);
        std::cout << arr.get_element(1) << std::endl;
    }
    catch (const std::exception& ex)
    {
        std::cout << ex.what() << std::endl;
    }

    return EXIT_SUCCESS;
}
