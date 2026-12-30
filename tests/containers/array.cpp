#include <array>
#include <iostream>

#include "../../containers/array.hpp"

using std::cout;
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
    const array<T, N>& stdarr,
    bool data_check = true
){
    /* Compare attrbutes */
    bool attr_identical = (
        (myarr.length() == stdarr.size())
    );

    /* Compare data */
    bool data_identical = true;
    if(data_check){
        for(size_t i = 0; i < N; i++)
            data_identical = data_identical && (myarr[i] == stdarr[i]);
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
// IGNORE test_1
bool test_1()
{
    char label[] = "Array instantiation with zero length";
    std::cout << label;

    Array<int, 0> myarr;
    array<int, 0> stdarr;
    bool cmp_result = cmp_array(myarr, stdarr);

    return (
        cmp_result
        && (myarr.begin() == myarr.end())
    );
}
*/


bool test_2()
{
    char label[] = "Array instantiation with non-zero length parameter";
    cout << label;

    const int N = 12;

    Array<int, N> myarr;
    array<int, N> stdarr;

    // Not checking data, since it could be randomly initialised
    bool cmp_result = cmp_array(myarr, stdarr, false);

    return cmp_result && (myarr.begin() + N == myarr.end());
}


bool test_3()
{
    char label[] = "Array initialisation with a brace initializer list";
    cout << label;

    const int N = 6;

    Array<int, N> myarr = {1, 3, 5, 0, -1, 8};
    array<int, N> stdarr = {1, 3, 5, 0, -1, 8};

    return cmp_array(myarr, stdarr) && (myarr.begin() + N == myarr.end());
}


bool test_4()
{
    char label[] = "Copy assignment operator with static array";
    cout << label;

    Array<int, 6> myarr;
    myarr = {1, 3, 5, 0, -1, 8};

    array<int, 6> stdarr;
    stdarr = {1, 3, 5, 0, -1, 8};

    return cmp_array(myarr, stdarr);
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
 * I was wrong, array is an aggregate. And this particular behaviour is tied to
 * C-arrays. See https://stackoverflow.com/q/17528249
 */
bool test_5()
{
    char label[] = "Array assignment to smaller initialiser list after \
initialisation";
    cout << label;

    Array<int, 6> myarr;
    myarr = {1, 3, 5, 0, -1, 8};

    array<int, 6> stdarr;
    stdarr = {1, 3, 5, 0, -1, 8};

    myarr = {1, 2, 3};
    stdarr = {1, 2, 3};

    return cmp_array(myarr, stdarr);
}


bool test_6()
{
    char label[] = "Iterator using range based for loop";
    std::cout << label;

    array<double, 4> stdarr = {1, 3.4, 2, 5.7809};
    Array<double, 4> myarr = {1, 3.4, 2, 5.7809};

    int i = 0;
    for(double value: myarr){
       if(value != stdarr[i++]) return false;
    }

    return true;
}


bool test_7()
{
    char label[] = "Reverse iterators with char[]";
    std::cout << label;

    Array<char, 10> myarr = {"Hello"};
    array<char, 10> stdarr = {"Hello"};

    bool cmp_result = cmp_array(myarr, stdarr);

    auto it1 = myarr.rbegin();
    auto it2 = stdarr.rbegin();
    while(it1 != myarr.rend() && it2 != stdarr.rend()){
        if(*it1++ != *it2++) return false;
    }

    return cmp_result;
}


bool test_8()
{
    char label[] = "const_iterators";
    std::cout << label;

    Array<char, 10> myarr = {"Hello"};
    array<char, 10> stdarr = {"Hello"};

    bool cmp_result = cmp_array(myarr, stdarr);

    auto it1 = myarr.cbegin();
    auto it2 = stdarr.cbegin();
    while(it1 != myarr.cend() && it2 != stdarr.cend()){
        if(*it1++ != *it2++) return false;
    }

    return cmp_result;
}


bool test_9()
{
    char label[] = "Fill test";
    cout << label;

    Array<array<char, 5>, 20> myarr;
    array<array<char, 5>, 20> stdarr;
    bool cmp_result = cmp_array(myarr, stdarr, false);

    array<char, 5> a {"Hell"};
    myarr.fill(a);              // lvalue test
    stdarr.fill(a);
    cmp_result = cmp_result && cmp_array(myarr, stdarr);

    myarr.fill({"Worl"});       // rvalue test
    stdarr.fill({"Worl"});
    cmp_result = cmp_result && cmp_array(myarr, stdarr);

    return cmp_result;
}


bool test_10()
{
    char label[] = "Swap test";
    cout << label;

    Array<char, 20> myarr1 {"Hello World"};
    array<char, 20> stdarr1 {"Hello World"};

    Array<char, 20> myarr2 {"testing array"};
    array<char, 20> stdarr2 {"testing array"};
    bool cmp_result = cmp_array(myarr1, stdarr1);
    cmp_result = cmp_result && cmp_array(myarr2, stdarr2);

    myarr1.swap(myarr2);
    stdarr1.swap(stdarr2);
    cmp_result = cmp_result && cmp_array(myarr1, stdarr1);
    cmp_result = cmp_result && cmp_array(myarr2, stdarr2);

    return cmp_result;
}


bool test_11()
{
    char label[] = "Relational operators <, > and !=";
    cout << label;

    Array<char, 20> myarr1 {"Hello World"};
    Array<char, 20> myarr2 {"Hello, World"};
    // 0x20 (SPACE) is smaller than 0x2C (COMMA)

    bool result = (
        (myarr1 < myarr2) && !(myarr1 > myarr2) && (myarr1 != myarr2)
    );

    return result;
}
