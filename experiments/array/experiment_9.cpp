/*
 * Exeriment:
 * How to get excess initilizer for my custom array?
 */

#include <iostream>
#include <initializer_list>

using std::cout;
using std::endl;
using std::initializer_list;

template <size_t N>
class Array
{
public:
    int arr[N];


};

int main(){
    Array<1> a {1, 2, 3};       // No matching constructor
    Array<1> b;
    b = {1, 2, 3};     // static assert failed - That I want
    int c[0];
}
