/*
 * Exeriment:
 * What happens when using new with 0 as count?
 *
 * The outputs change meaning it has done something to the pointer value but it
 * has not allocated mem since the count is 0
 */

#include <iostream>


int main(){
    int* p;
    std::cout << p << std::endl;

    p = new int[0];
    std::cout << p << std::endl;
}
