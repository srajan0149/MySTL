#include <iostream>
#include <type_traits>

using std::conditional;
using std::cout;
using std::endl;

template <typename T, bool isConst>
class Test
{
public:
  Test(int i){}
  Test(){}

  conditional<isConst, const int, int>::type test(Test<T, isConst> t)
  {
    return 0;
  }

  Test<T, isConst> test(Test<T, !isConst> t)
  {
    return 0;
  }
};


template <typename T>
using Test1 = Test<T, true>;

template <typename T>
using Test2 = Test<T, false>;


int main()
{
    Test1<int> t1;
    cout << typeid(t1.test(t1)).name() << endl;

    Test2<int> t2;
    cout << typeid(t2.test(t2)).name() << endl;
    
    cout << typeid(t1.test(t2)).name() << endl;
    cout << typeid(t2.test(t1)).name() << endl;
}
