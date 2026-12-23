#include <array>
#include <iostream>

#include "../../containers/array.hpp"

using std::cout;
using std::endl;
using std::array;

// I follow the general pattern that classes should be named PascalCase
using mystl::Array;

/*
 * Explain your test here if its not clear by the label
 */
bool test_template(){
    char label[] = "One line description of test function";
    cout << label;

    return true;
}

/*
 * Function to compare mystl::Array and std::Array
 */
template <typename T, size_t N>
bool cmp_array(
    const Array<T, N>& myarr,
    const array<T, N>& stlarr,
    bool data_check = true
){
    /* Compare attrbutes */
    bool attr_identical = (
        (myarr.length() == stlarr.size())
    );

    /* Compare data */
    bool data_identical = true;
    if(data_check){
        for(size_t i = 0; i < N; i++)
            data_identical = data_identical && (myarr[i] == stlarr[i]);
    }
    return (attr_identical && data_identical);
}

/*******************************************************************************
 * Initialisation behaviour
 ******************************************************************************/

/*
 * I feel ridiculed by the fact of having an static array of length 0
 * so I wont support it.
 */

/*
// IGNORE test1
bool test1()
{
    char label[] = "Array instantiation with zero length";
    std::cout << label;

    Array<int, 0> myarr;
    array<int, 0> stlarr;
    bool cmp_result = cmp_array(myarr, stlarr);

    return (
        cmp_result
        && (myarr.begin() == myarr.end())
    );
}
*/


bool test2()
{
    char label[] = "Array instantiation with non-zero length";
    cout << label;

    const int N = 12;

    Array<int, N> myarr;
    array<int, N> stlarr;

    // Not checking data, since it could be randomly initilised
    bool cmp_result = cmp_array(myarr, stlarr, false);

    return cmp_result && (myarr.begin() + N == myarr.end());
}


bool test3()
{
    char label[] = "Array instantiation with a initializer list";
    cout << label;

    Array<int, 6> myarr = {1, 3, 5, 0, -1, 8};
    array<int, 6> stlarr = {1, 3, 5, 0, -1, 8};

    return cmp_array(myarr, stlarr);
}


bool test4()
{
    char label[] = "Array initialisation with a initialiser list";
    cout << label;

    Array<int, 6> myarr;
    myarr = {1, 3, 5, 0, -1, 8};

    array<int, 6> stlarr;
    stlarr = {1, 3, 5, 0, -1, 8};

    return cmp_array(myarr, stlarr);
}


/*
 * In std::array, all three of the following things cause zeroing out all
 * other remaining elements
 * - instantiation with initialiser list of smaller length
 * - initialisation with initialiser list of smaller length
 * - using assignment with initializer list of smaller length
 *
 *
 * This specific test is very much implementation dependent, and does not affect
 * the actual usage of the library, so I think we can skip that.
 */
bool test5()
{
    char label[] = "Array assignment to smaller initialiser list after \
initialisation";
    cout << label;

    Array<int, 6> myarr;
    myarr = {1, 3, 5, 0, -1, 8};

    array<int, 6> stlarr;
    stlarr = {1, 3, 5, 0, -1, 8};

    myarr = {1, 2, 3};
    stlarr = {1, 2, 3};

    return cmp_array(myarr, stlarr);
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
