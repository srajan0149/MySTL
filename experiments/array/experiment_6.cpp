/*
 * This was valid before I replaced malloc/free with new/delete
 * Exeriment:
 * What happens if I zero out the memory which actually holds vector
 * objeects ? Does it destructs those vectors or leak memory?
 *
 */

#include <iostream>

#include "../../containers/array/array.hpp"


int main(){
    mystl::Array<mystl::Array<int, 2>, 1> arr;
    mystl::Array<int, 2> a {1, 2};

    arr[0] = a;
    /*
     *  The above statement gives seg fault since no constructors are called
     *  for the nested objects.
     *  Thats because of using malloc
     */

    std::cout << arr[0][0] << std::endl;
}
