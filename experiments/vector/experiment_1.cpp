/*
 * Seeing if RAII actually does anything to the length?
 */


#include <iostream>
#include <vector>

using std::vector;
using std::cout;
using std::endl;

int main(){
  vector<int> v(5);
  cout << v.size() << " " << v.capacity() << endl;

  v.push_back(67);
  cout << v.size() << " " << v.capacity() << endl;

  v.resize(3);
  cout << v.size() << " " << v.capacity() << endl;
}
