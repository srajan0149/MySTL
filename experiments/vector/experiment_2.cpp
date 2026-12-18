/*
 * Can we access private members of other objects?
 *
 * Ofcouse not. I just wanted to try that because if the object of same class,
 * even private objects can be accesses. Whatever be the case, I just made a
 * recursive object which is not physically possible.
 */


#include <iostream>

using std::cout;
using std::endl;


class Man
{
private:
  int m_salary;

public:
  Man(int salary): m_salary{salary} {}

  void askAge(Woman woman)
  {
    cout << woman.m_age << endl;
  }
};


class Woman
{
private:
  int m_age;

public:
  Woman(int age): m_age{age} {}

  void askSalary(Man man)
  {
    cout << man.m_salary << endl;
  }
};



int main(){
  Man man1(1200);
  Woman woman1(28);

  man1.askAge(woman1);
  woman1.askSalary(man1);
}
