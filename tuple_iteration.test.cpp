/* Testing tuples.
 * Iterating through a std::tuple
 */

#include <iostream>
#include <string>
#include <tuple>
#include <utility>

#ifndef TUPLE_ITERATION_H
#include "tuple_iteration.h"
#endif


/* ***:
 * TODO
   [ ] declare classes SQLstring and SQLbool
       for proper insertion (operator<<)
   [ ] alternatively, declare class SQLoptional<T>
       for proper insertion (operator<<)
 */
template<std::size_t I = 0, typename... Tp>
inline typename std::enable_if<I == sizeof...(Tp), void>::type
print(std::tuple<Tp...>& t)
{/* do nothing */}

template<std::size_t I = 0, typename... Tp>
inline typename std::enable_if<I+1 == sizeof...(Tp), void>::type
print(std::tuple<Tp...>& t)
{
  std::cout << std::get<I>(t);
  //print<I + 1, Tp...>(t);
}

template<std::size_t I = 0, typename... Tp>
inline typename std::enable_if<I+1  < sizeof...(Tp), void>::type
print(std::tuple<Tp...>& t)
{
  std::cout << std::get<I>(t) << ',';
  print<I + 1, Tp...>(t);
}



std::tuple<int,std::string, float> myt0(3,"John's affairs", 3.1415);

using namespace std;

int main() {

  cout << "Test print_tuple(TUPLE,FUNCTIONAL):\n";
  PrintFunctional pf(std::cout);
  print_tuple<0, PrintFunctional, int, std::string, float>(myt0,pf);
  cout << "\n\n";


  std::tuple t{42, 'a', 4.2}; // Another C++17 feature: class template argument deduction
  cout << "Printing tuple \'t\' with global print(TUPLE): ";
  print(t);
  cout << "Printing tuple \'myt0\' with global print(TUPLE): ";
  print(myt0);

  cout << "Printing tuple \'t\' with a fold expression: ";
    std::apply([](auto&&... args) {((std::cout << args << ','), ...);}, t);


  return 0;
}
