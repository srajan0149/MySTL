#include <iostream>
#include <format>

#include "../../containers/array.hpp"

char test1_label[] = "Array instantiation with zero length";
int test1()
{
    mystl::Array<int, 0> arr;
    return !(arr.begin() == arr.end());
}


char test2_label[] = "Array instantiation with non-zero length";
int test2()
{
    mystl::Array<int, 5> arr;
    return !(arr.begin() + 5 == arr.end());
}


char test3_label[] = "Array initialisation with a static array";
int test3()
{
    mystl::Array<int, 6> arr;
    arr = {1, 3, 5, 0, -1, 8, 8};

    int i = 0;
    for(int value : {1, 3, 5, 0, -1, 8}){
        if(value != arr[i++]) return -1;
    }

    return 0;
}


char test4_label[] = "Array instantiation with a static array";
int test4()
{
    mystl::Array<int, 6> arr = {1, 3, 5, 0, -1, 8};

    int i = 0;
    for(int value : {1, 3, 5, 0, -1, 8}){
        if(value != arr[i++]) return -1;
    }

    return 0;
}

int main()
{
    int N = 4;

    int (*tests[])() = {
        test1,
        test2,
        test3,
        test4
    };

    char* labels[] = {
    	test1_label,
    	test2_label,
    	test3_label,
    	test4_label,
    };

    for(int i = 0; i < N; i++){
        int ret = tests[i]();
        std::cout << std::format(
            "Test {}: {} - {}",
            i+1,
            ret ? "Failed" : "Passed",
            labels[i]
        ) << std::endl;
    }
}
