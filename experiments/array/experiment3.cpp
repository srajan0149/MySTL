/*
 * Exeriment:
 * What happens to other values in an array when it is initialised or
 * re-assigned to initializer list of smaller length?
 *
 * They are zeroed out
 */

#include<iostream>
#include <array>

using namespace std;


int main(){
    array<int, 10> arr;

    for(int value: arr) cout << value << " ";
    cout << endl;
    // Output:
    // random values

    arr = {0, 1, 2, 3, 4, 5, 6, 7};

    for(int value: arr) cout << value << " ";
    cout << endl;
    // Output:
    // 0 1 2 3 4 5 6 7 0 0


    arr = {0, -1, -2, -3};
    for(int value: arr) cout << value << " ";
    cout << endl;
    // Output:
    // 0 -1 -2 -3 0 0 0 0 0 0
}
