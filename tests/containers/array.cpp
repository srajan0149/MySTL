#include <iostream>
#include <format>

#include "../../containers/array.hpp"

bool test1()
{
    char label[] = "Array instantiation with zero length";
    std::cout << label;
    mystl::Array<int, 0> arr;
    return (arr.begin() == arr.end());
}


bool test2()
{
    char label[] = "Array instantiation with non-zero length";
    std::cout << label;
    mystl::Array<int, 5> arr;
    return (arr.begin() + 5 == arr.end());
}


bool test3()
{
    char label[] = "Array initialisation with a initialiser list";
    std::cout << label;
    mystl::Array<int, 6> arr;
    arr = {1, 3, 5, 0, -1, 8, 8};

    int i = 0;
    for(int value : {1, 3, 5, 0, -1, 8}){
        if(value != arr[i++]) return false;
    }

    return true;
}


bool test4()
{
    char label[] = "Array instantiation with a initializer list";
    std::cout << label;

    mystl::Array<int, 6> arr = {1, 3, 5, 0, -1, 8};

    int i = 0;
    for(int value : {1, 3, 5, 0, -1, 8}){
        if(value != arr[i++]) return false;
    }

    return true;
}
