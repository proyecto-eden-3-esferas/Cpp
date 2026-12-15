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

template <typename T>
void print_as_SQL(std::ostream& o, const T& t) {o << t;};
template <>
void print_as_SQL(std::ostream& o, const std::string& s) {o << '\'' << s << '\'';};

/* Another approach that works:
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

/*
template <typename T, typename... ARGS, std::size_t N>
void sql_print_old(std::ostream& o, const std::tuple<T,ARGS...> & tpl) {
  print_as_SQL<T>(o, std::get<N>(tpl));
  o << ", ";
  if(sizeof... (ARGS) > 0)
    sql_print_old<ARGS..., N + 1>(tpl);
}
*/

/*
template <std::size_t N, typename... ARGS>
void sql_print_former(std::ostream& o, const std::tuple<ARGS...> & tpl) {
  //constexpr std::size_t len = sizeof...(ARGS);
  const std::size_t len = 3;
  print_as_SQL(o, std::get<N>(tpl));

  if(len > (N+1)) {
  //if(N < 2) {
    o << ", ";
    sql_print_former<N+1, ARGS...>(o,tpl);
  }

}
*/

/*
template <std::size_t N, typename... ARGS>
void sql_print(std::ostream& o, const std::tuple<ARGS...> & tpl) {
  //constexpr std::size_t len = sizeof...(ARGS);
  sql_print<N-1,ARGS...>(o, tpl);
  print_as_SQL(o, std::get<N>(tpl));
};
template <                typename... ARGS>
void sql_print<0,ARGS...>(std::ostream& o, const std::tuple<ARGS...> & tpl) {
  //constexpr std::size_t len = sizeof...(ARGS);
  sql_print<0,ARGS...>(o, tpl);
};
 */


std::tuple<int,std::string, float> myt0(3,"John's affairs", 3.1415);

using namespace std;

int main() {

  cout << "Test print_tuple(TUPLE,FUNCTIONAL):\n";
  PrintFunctional pf(std::cout);
  print_tuple<0, PrintFunctional, int, std::string, float>(myt0,pf);
  cout << "\n\nNow test \'print_as_SQL(OSTREAM,ELEM)\'\n";

  print_as_SQL(cout, std::get<0>(myt0));
  cout << ' ';
  print_as_SQL(cout, std::get<1>(myt0));
  cout << ' ';
  print_as_SQL(cout, std::get<2>(myt0));
  cout << ' ';
  cout << '\n';

  std::tuple t{42, 'a', 4.2}; // Another C++17 feature: class template argument deduction
  cout << "Printing tuple \'t\' with global print(TUPLE): ";
  print(t);
  cout << "Printing tuple \'myt0\' with global print(TUPLE): ";
  print(myt0);

  cout << "Printing tuple \'t\' with a fold expression: ";
    std::apply([](auto&&... args) {((std::cout << args << ','), ...);}, t);

  /*
  cout << "Now try to print a tuple with function \'sql_print()...\n";
  sql_print<2, int, std::string, float>(cout, myt0);
  */


  return 0;
}
