/* Testing tuples.
 * Iterating through a std::tuple
 */

#include <iostream>
#include <optional>
#include <string>
#include <tuple>
#include <utility>

#ifndef TUPLE_ITERATION_H
#include "tuple_iteration.h"
#endif

#ifndef DONT_PRINT_FOLD
#define PRINT_FOLD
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



std::tuple<int, std::string, float>                              myt0(3,   "John's affairs", 3.1415);
std::tuple<bool,std::string, float, std::optional<std::string> > myt1(true,"John's affairs", 3.1415, "something");
std::tuple<int, std::string, float, std::optional<std::string> > myt2(3,   "John's affairs", 3.1415, std::nullopt);

using namespace std;

int main() {


  cout << "Test print_tuple(TUPLE,FUNCTIONAL) on \'myt0\', \'myt1\' and \'myt2\':\n";
  PrintFunctionalStateful pf(std::cout);
  print_tuple<0, PrintFunctionalStateful, int, std::string, float>(myt0,pf);
  cout << std::endl;
  print_tuple(myt0,pf);
  cout << std::endl;
  print_tuple<0, PrintFunctionalStateful, bool,std::string, float>(myt1,pf);
  cout << std::endl;
  print_tuple<0, PrintFunctionalStateful, int, std::string, float>(myt2,pf);
  cout << "\n\n";

  cout << "Test print_tuple(TUPLE,SQL_FUNCT)  on \'myt0\', \'myt1\' and \'myt2\':\n";
  PrintSQLFunctional psqlf('\'');
  print_tuple<0, PrintSQLFunctional, int, std::string, float>(myt0,psqlf,std::cout);
  cout << std::endl;
  print_tuple<0, PrintSQLFunctional, bool,std::string, float>(myt1,psqlf,std::cout);
  cout << std::endl;
  print_tuple<0, PrintSQLFunctional, int, std::string, float>(myt2,psqlf,std::cout);
  cout << "\n\n";


  std::tuple t{42, 'a', 4.2}; // Another C++17 feature: class template argument deduction
  cout << "Printing tuple \'t\' with global print(TUPLE): ";
  print(t);
  cout << std::endl;
  cout << "Printing tuple \'myt0\' with global print(TUPLE): ";
  print(myt0);
  cout << std::endl;

#ifdef PRINT_FOLD
  cout << "Printing tuple \'t\' with a fold expression: ";
  std::apply([](auto&&... args) {((std::cout << args << ','), ...);}, t);
  cout << std::endl << "... a spurious comma (\',\') is appended." << std::endl;
#endif

  return 0;
}
