/*
 * Does negative indexing workds. As far as I remember in the Computer systems
 * course, A[i] is compiled into A + sizeof(value_type) * i);
 * So if the pointer is offest, and i is negative it should still work.
 * Even i[A] works, it would not make sense if negatives are not allowed
 *
 * Yup, it works
 */
#include <iostream>
#include <vector>


using std::cout;
using std::endl;
using std::vector;

int main()
{
    vector<int> v {1, 2, 3, 4, 5, 6};
    auto iterator = v.begin() + 3;      // points to value 4
    cout << *iterator << endl;

    cout << iterator[0] << endl;        // should print 4
    cout << iterator[-2] << endl;       // should print 2

    // Okay, operand types are not compatible, its fine since you have
    // overloaded the subscript method on integers
    cout << -2[iterator] << endl;       // Idk what'll happen

    cout << 3[v] << endl;               // This also doesnt work

    auto ptr = v.data();
    ptr++;
    cout << -1[ptr] << endl;            // This should definitely work
}
