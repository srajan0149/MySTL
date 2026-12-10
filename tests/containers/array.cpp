#include <array>
#include <iostream>

#include "../../containers/array/array.hpp"

/*
 * Explain your test here if its not clear by the label
 */
bool test_template(){
    char label[] = "One line description of test function";
    std::cout << label;

    return true;
}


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
    char label[] = "Array instantiation with a initializer list";
    std::cout << label;

    mystl::Array<int, 6> arr = {1, 3, 5, 0, -1, 8};

    int i = 0;
    for(int value : {1, 3, 5, 0, -1, 8}){
        if(value != arr[i++]) return false;
    }

    return true;
}


bool test4()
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


/*
 * In std::array, all three of the following things cause zeroing out all
 * other remaining elements
 * - instantiation with initialiser list of smaller length
 * - initialisation with initialiser list of smaller length
 * - using assignment with initializer list of smaller length
 */
bool test5()
{
    char label[] = "Array assignment to smaller initialiser list after initialisation";
    std::cout << label;

    std::array<int, 6> stdarr;
    mystl::Array<int, 6> arr;
    stdarr = {1, 3, 5, 0, -1, 8};
    arr =    {1, 3, 5, 0, -1, 8};

    stdarr = {1, 2, 3};
    arr = {1, 2, 3};

    int i = 0;
    for(int value : stdarr){
        if(value != arr[i++]) return false;
    }

    return true;
}


bool test6(){
    char label[] = "Iterator using range based for loop";
    std::cout << label;

    std::array<double, 4> stdarr = {1, 3.4, 2, 5.7809};
    mystl::Array<double, 4> arr = {1, 3.4, 2, 5.7809};

    int i = 0;
    for(double value: arr){
       if(value != stdarr[i++]) return false;
    }

    return true;
}
