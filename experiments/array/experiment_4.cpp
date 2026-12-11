/*
 * Exeriment:
 * What happens when we use operator[] on a const Array?
 *
 * Does not work unless you overload them also with const
 */

#include <iostream>
#include <array>

#include "../../containers/array/array.hpp"


int main(){
    std::array<int, 5> arr1 {1, 3, 4};
    std::cout << arr1[2];

    const std::array<int, 5> arr2 {1, 3, 4};
    std::cout << arr2[2];

    mystl::Array<int, 5> arr3 {1, 3, 4};
    std::cout << arr3[2];

    const mystl::Array<int, 5> arr4 {1, 3, 4};
    std::cout << arr4[2];
    /*
     * No viable overloaded operator[] for type 'const mystl::Array<int, 5>'
     */
}
