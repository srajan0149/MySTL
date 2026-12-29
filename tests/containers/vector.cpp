#include <vector>
#include <iostream>

#include "../../containers/vector.hpp"

using std::cout;
using std::vector;

using mystl::Vector;


/*******************************************************************************
 * Function to compare mystl::Array and std::Array
 ******************************************************************************/
template <typename T>
bool cmp_vec(
    const Vector<T>& myvec,
    const vector<T>& stdvec,
    bool data_check = true
){
    // Compare attrbutes
    bool attr_identical = (
        (myvec.length() == stdvec.size())
    // &&  (myvec.capacity() == stdvec.capacity())
    );

    if(!attr_identical) return false;

    // Compare data
    if(data_check){
        for(size_t i = 0; i < myvec.length(); i++)
            if(myvec[i] != stdvec[i]) return false;
    }

    return true;
}


/*******************************************************************************
 * Explain your test here if its not clear by the label
 ******************************************************************************/
bool test_template(){
    char label[] = "One line description of test function";
    cout << label;

    return true;
}


/*******************************************************************************
 * Initialisation tests
 ******************************************************************************/
bool test1()
{
    char label[] = "Empty Initialisation";
    cout << label;

    Vector<int> v1;
    Vector<int> v2 {};
    return true;
}


bool test2()
{
    char label[] = "Initialisation with size";
    cout << label;

    Vector<int> myvec(5);
    vector<int> stdvec(5);

    cout << myvec.length();
    cout << stdvec.size();

    return cmp_vec(myvec, stdvec, false);
}


bool test3()
{
    char label[] = "Brace Initializer list";
    cout << label;

    Vector<int> myvec {1, 2, 3};
    vector<int> stdvec {1, 2, 3};

    return cmp_vec(myvec, stdvec);
}
