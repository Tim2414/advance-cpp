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

    smart_array(const smart_array& arrCopy) : size{arrCopy.size}, capacity(arrCopy.capacity)
    {
        arr = new int[arrCopy.capacity];

        for(size_t index{}; index < arrCopy.size; index++)
        {
            arr[index] = arrCopy[index];
        }
    }

    smart_array& operator=(const smart_array& arrCopy)
    {
        if (this == &arrCopy)
        {
            return *this;
        }

        int* arrCopyNew = new int[arrCopy.capacity];

        for(size_t index{}; index < arrCopy.size; index++)
        {
            arrCopyNew[index] = arrCopy[index];
        }

        delete[] arr;

        arr = arrCopyNew;
        size = arrCopy.size;
        capacity = arrCopy.capacity;

        return *this;
    }

    int get_element(size_t var) const
    {
        if (var >= size )
        {
            throw std::out_of_range("Invalid element index!");
        }

        return arr[var];
    }

    size_t get_size() const
    {
        return size;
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
    smart_array arr(5);
    arr.add_element(1);
    arr.add_element(4);
    arr.add_element(155);

    smart_array new_array(2);
    new_array.add_element(44);
    new_array.add_element(34);

    arr = new_array;

    for (size_t i = 0; i < arr.get_size(); i++)
    {
        std::cout << arr.get_element(i) << " ";
    }

    std::cout << "\n";

    return EXIT_SUCCESS;
}
