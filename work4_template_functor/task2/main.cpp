#include <iostream>
#include <stdexcept>

template<typename T>
class table
{
private:
    T** arr{nullptr};
    size_t row;
    size_t col;

public:
    table(size_t rowArray, size_t colArray) : row{rowArray}, col{colArray}
    {
        if (row == 0 or col == 0)
        {
            throw std::invalid_argument("Invalid matrix size");
        }

        arr = new T*[row];

        for (size_t i{}; i < row; i++)
        {
            arr[i] = new T[col]{};
        }

    }

    ~table()
    {
        for (size_t i{}; i < row; i++)
        {
            delete[] arr[i];
        }

        delete[] arr;
    }

    table(const table&) = delete;
    table& operator=(const table&) = delete;

    const T* operator[](size_t index) const
    {
        if (index >= row)
        {
            throw std::out_of_range("Invalid row index");
        }

        return arr[index];
    }

    T* operator[](size_t index)
    {
        if (index >= row)
        {
            throw std::out_of_range("Invalid row index");
        }

        return arr[index];
    }

    size_t Size() const
    {
        return col * row;
    }


};

int main()
{
    auto test = table<int>(2, 3);
    test[0][0] = 4;
    std::cout << test[0][0];
    return EXIT_SUCCESS;
}
