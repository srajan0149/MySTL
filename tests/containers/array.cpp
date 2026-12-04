#include <iostream>
#include <format>

#include "../../containers/array.hpp"

char test1_label[] = "Array initialisation with zero length";
int test1()
{
    mystl::Array<int, 0> arr;
    return !(arr.begin() == arr.end());
}


char test2_label[] = "Array initialisation with non-zero length";
int test2()
{
    mystl::Array<int, 5> arr;
    return !(arr.begin() + 5 == arr.end());
}

int main()
{
    int N = 2;

    int (*tests[])() = {
        test1,
        test2
    };

    char* labels[] = {
    	test1_label,
    	test2_label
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
