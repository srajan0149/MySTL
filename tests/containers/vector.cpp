#include <vector>
#include <iostream>
#include <string>

#include "../../containers/vector.hpp"

using std::cout;
using std::vector;
using std::string;

using mystl::Vector;


/*******************************************************************************
 * Function to compare mystl::Array and std::Array
 ******************************************************************************/
template <typename T>
bool cmp_vec(
    const Vector<T>& myvec,
    const vector<T>& stdvec,
    bool capcity_check = true,
    bool data_check = true
){
    // Compare attrbutes
    bool attr_identical = (
        (myvec.length() == stdvec.size())
    &&  (capcity_check ? (myvec.capacity() == stdvec.capacity()) : true)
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
bool test_1()
{
    char label[] = "Empty Initialisation";
    cout << label;

    Vector<int> v1;
    Vector<int> v2 {};
    return true;
}


bool test_2()
{
    char label[] = "Initialisation with size";
    cout << label;

    Vector<int> myvec(5);
    vector<int> stdvec(5);

    return cmp_vec(myvec, stdvec, true, false);
}


bool test_3()
{
    char label[] = "Initialisation with size and lvalue reference";
    cout << label;

    string str = "Hello World";

    Vector<string> myvec(5, str);
    vector<string> stdvec(5, str);

    return cmp_vec(myvec, stdvec, true, true);
}


bool test_4()
{
    char label[] = "Initialisation with iterators";
    cout << label;

    string str = "Hello World";

    Vector<char> myvec(str.begin(), str.end());
    vector<char> stdvec(str.begin(), str.end());

    return cmp_vec(myvec, stdvec, false, true);
}


bool test_5()
{
    char label[] = "Copy constructor";
    cout << label;

    Vector<int> myvec1 {1, 2, 3};
    Vector<int> myvec2(myvec1);
    vector<int> stdvec1 {1, 2, 3};
    vector<int> stdvec2(stdvec1);

    return cmp_vec(myvec2, stdvec2);
}


bool test_6()
{
    char label[] = "Move constructor";
    cout << label;

    Vector<double> myvec(Vector<double>({1, 2, 3, -5.9}));
    vector<double> stdvec(vector<double>({1, 2, 3, -5.9}));

    return cmp_vec(myvec, stdvec, true);
}


bool test_7()
{
    char label[] = "Brace list initialisation";
    cout << label;

    Vector<double> myvec {1, 2, 3, -5.9};
    vector<double> stdvec {1, 2, 3, -5.9};

    return cmp_vec(myvec, stdvec, true);
}


/*******************************************************************************
 * Copy assignment operator tests
 ******************************************************************************/
bool test_8()
{
    char label[] = "Copy assignment through vector lvalue reference";
    cout << label;

    Vector<double> myvec1 {1, 2, 3, -5.9};
    Vector<double> myvec2 = myvec1;

    vector<double> stdvec1 {1, 2, 3, -5.9};
    vector<double> stdvec2 = stdvec1;

    return cmp_vec(myvec2, stdvec2, true);
}


bool test_9()
{
    char label[] = "Copy assignment through vector rvalue reference";
    cout << label;

    Vector<double> myvec = Vector<double>({1, 2, 3, -5.9});

    vector<double> stdvec = vector<double>({1, 2, 3, -5.9});

    return cmp_vec(myvec, stdvec, true);
}


bool test_10()
{
    char label[] = "Copy assignment through initializer list";
    cout << label;

    Vector<double> myvec = {1, 2, 3, -5.9};

    vector<double> stdvec = {1, 2, 3, -5.9};

    return cmp_vec(myvec, stdvec, true);
}


/*******************************************************************************
 * Iterator tests
 ******************************************************************************/
bool test_11()
{
    char label[] = "Range based for loop";
    cout << label;

    Vector<int> myvec {56, 454, 23456, 6942, -32, -2323};
    vector<int> stdvec{56, 454, 23456, 6942, -32, -2323};

    size_t i = 0;
    for(int val: myvec){
        if(val != stdvec[i++]) return false;
    }

    return true;
}


bool test_12()
{
    char label[] = "Reverse iterators";
    cout << label;

    Vector<int> myvec {56, 454, 23456, 6942, -32, -2323};
    vector<int> stdvec{56, 454, 23456, 6942, -32, -2323};

    auto it1 = myvec.rbegin();
    auto it2 = stdvec.rbegin();
    while(it1 != myvec.rend() && it2 != stdvec.rend()){
        if(*it1++ != *it2++) return false;
    }

    return true;
}


bool test_13()
{
    char label[] = "Const reverse iterators";
    cout << label;

    Vector<int> myvec {56, 454, 23456, 6942, -32, -2323};
    vector<int> stdvec{56, 454, 23456, 6942, -32, -2323};

    auto it1 = myvec.crbegin();
    auto it2 = stdvec.crbegin();
    while(it1 != myvec.crend() && it2 != stdvec.crend()){
        if(*it1++ != *it2++) return false;
    }

    return true;
}


/*******************************************************************************
 * Capcity tests
 ******************************************************************************/
bool test_14()
{
    char label[] = "Resize with length";
    cout << label;

    Vector<int> myvec {56, 454, 23456, 6942, -32, -2323};
    vector<int> stdvec{56, 454, 23456, 6942, -32, -2323};

    myvec.resize(10);
    stdvec.resize(10);

    bool cmp_result = cmp_vec(myvec, stdvec, false);

    myvec.resize(3);
    stdvec.resize(3);

    cmp_result = cmp_result && cmp_vec(myvec, stdvec, false);
    return cmp_result;
}


bool test_15()
{
    char label[] = "Resize with length and value";
    cout << label;

    Vector<char> myvec  {'s','t','r','i','n','g'};
    vector<char> stdvec {'s','t','r','i','n','g'};

    myvec.resize(8, 'X');
    stdvec.resize(8, 'X');

    return cmp_vec(myvec, stdvec, false);
}


bool test_16()
{
    char label[] = "Reserve";
    cout << label;

    Vector<char> myvec(67);
    vector<char> stdvec(67);

    myvec.reserve(120);
    stdvec.reserve(120);

    return (myvec.capacity() == stdvec.capacity());
}


bool test_17()
{
    char label[] = "Shrink to fit";
    cout << label;

    Vector<int> myvec(47);
    vector<int> stdvec(47);

    myvec  = {1, 2, 3, -5, 9};
    stdvec = {1, 2, 3, -5, 9};

    // Honestly this was unexpected
    // std::vector does not descrease the capacity
    return cmp_vec(myvec, stdvec, false);
}


/*******************************************************************************
 * Modifier tests
 ******************************************************************************/
bool test_18()
{
    char label[] = "Assign using iterators";
    cout << label;

    Vector<char> myvec(42);
    vector<char> stdvec(42);

    string s = "Hello World";

    myvec.assign(s.begin(), s.end());
    stdvec.assign(s.begin(), s.end());

    return cmp_vec(myvec, stdvec, false);
    // After this, I think I should'nt have tested capacity
    // as I dont know what logic they used in it.
}


bool test_19()
{
    char label[] = "Assign using length and value reference";
    cout << label;

    Vector<float> myvec(23);
    vector<float> stdvec(23);

    float value = 3.14159265;

    myvec.assign(13, value);
    stdvec.assign(13, value);

    return cmp_vec(myvec, stdvec);
}


bool test_20()
{
    char label[] = "Assign using initializer list";
    cout << label;

    Vector<float> myvec(23);
    vector<float> stdvec(23);

    myvec.assign( {1, 2, 3, 4, -4229});
    stdvec.assign({1, 2, 3, 4, -4229});

    return cmp_vec(myvec, stdvec);
}


bool test_21()
{
    char label[] = "Push back taking lvalue reference";
    cout << label;

    Vector<string> myvec(21);
    vector<string> stdvec(21);

    string s = "Happy New Year";

    myvec.push_back(s);
    stdvec.push_back(s);

    return cmp_vec(myvec, stdvec, false);
}


bool test_22()
{
    char label[] = "Push back taking rvalue reference";
    cout << label;

    Vector<string> myvec(21);
    vector<string> stdvec(21);

    myvec.push_back("Happy New Year");
    stdvec.push_back("Happy New Year");

    return cmp_vec(myvec, stdvec, false);
}


bool test_23()
{
    char label[] = "Pop back";
    cout << label;

    Vector<double> myvec {1, 2, 3, -5.9};
    vector<double> stdvec {1, 2, 3, -5.9};

    myvec.pop_back();
    stdvec.pop_back();

    return cmp_vec(myvec, stdvec);
}


bool test_24()
{
    char label[] = "Insert using iterator and lvalue reference";
    cout << label;

    Vector<double> myvec {1, 2, 3, -5.9};
    vector<double> stdvec {1, 2, 3, -5.9};

    double value1 = -3.1415;
    double value2 = -6.1415;

    myvec.insert(myvec.begin(), value1);
    myvec.insert(myvec.begin() + 4, value2);

    stdvec.insert(stdvec.begin(), value1);
    stdvec.insert(stdvec.begin() + 4, value2);

    return cmp_vec(myvec, stdvec);
}


bool test_25()
{
    char label[] = "Insert using iterator and lvalue reference";
    cout << label;

    Vector<double> myvec {1, 2, 3, -5.9};
    vector<double> stdvec {1, 2, 3, -5.9};

    myvec.insert(myvec.begin(), -14);
    myvec.insert(myvec.begin() + 4, -901);

    stdvec.insert(stdvec.begin(), -14);
    stdvec.insert(stdvec.begin() + 4, -901);

    return cmp_vec(myvec, stdvec);
}


bool test_26()
{
    char label[] = "Insert using iterator, length and lvalue reference";
    cout << label;

    Vector<int> myvec {1, 2, 3, -5};
    vector<int> stdvec {1, 2, 3, -5};

    int value1 = -3;
    int value2 = -6;

    myvec.insert(myvec.begin(),      5, value1);
    myvec.insert(myvec.begin() +  4, 2, value2);

    stdvec.insert(stdvec.begin(),    5, value1);
    stdvec.insert(stdvec.begin() + 4, 2, value2);

    cout << std::endl;
    for(auto val: myvec) cout << val << " ";
    cout << std::endl;

    for(auto val: stdvec) cout << val << " ";
    cout << std::endl;
    return cmp_vec(myvec, stdvec, false);
}
