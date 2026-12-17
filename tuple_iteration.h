#ifndef TUPLE_ITERATION_H
#define TUPLE_ITERATION_H

#include <iostream>
#include <optional>
#include <string>
#include <tuple>
#include <utility>

#include "escaper.h"

/* Functions for iterating through elements of a std::tuple,
   also especially for printing its elements separated by commas,
   or whatever else
   - iterate_tuple(TUPLE,FUNCTOR)
   - print_tuple(TUPLE,FUNCTOR,OSTREAM=std::cout)
 * TODO:
   [ ] Write PrintSQLFunctionalBare such that,
       unlike non-bare PrintSQLFunctional,
       does NOT store a references to an std::ostream
   [ ] Check template parameter deduction in all cases or situations
   [?] Write functional PrintSQLdata, which should
       - print std::optional<T> accordingly
         (a non-initialized object should be printed as NULL)
       - enclose strings in single quotes
       - escape the characters in a string
   [ ] Add partial specializations for the first element (I==0):
         template<std::size_t I = 0, typename FUNCT, typename... Tp>
         inline typename std::enable_if<I==0, void>::type
         iterate_tuple(TUPLE,FUNCT)
   [ ]
 */

/* Three partial specializations of iterate_tuple(TUPLE,FUNCTIONAL): */
// When counter I is the last valid index: just print!
template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<I+1 == sizeof...(Tp), void>::type
iterate_tuple(std::tuple<Tp...>& t, FUNCT funct)
{
  funct(std::get<I>(t));
}
// Handle the first element:
template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<I==0, void>::type
iterate_tuple(std::tuple<Tp...>& t, FUNCT funct)
{
  funct(std::get<0>(t));
  iterate_tuple<1, FUNCT, Tp...>(t,funct);
}
// Handle in-between elements:
template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<(I > 0) && (I+1  < sizeof...(Tp)), void>::type
iterate_tuple(std::tuple<Tp...>& t, FUNCT funct)
{
  funct(std::get<I>(t));
  iterate_tuple<I + 1, FUNCT, Tp...>(t,funct);
}


/* Three partial specializations of print_tuple(TUPLE,FUNCTIONAL,OSTREAM),
   which will comma-separated print each tuple through FUNCTIONAL::operator()
*/
// Print the last element:
template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<I+1 == sizeof...(Tp), void>::type
print_tuple(std::tuple<Tp...>& t, FUNCT funct, std::ostream& os=std::cout)
{
  funct(std::get<I>(t));
}
// Print the first element:
template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<I==0, void>::type
print_tuple(std::tuple<Tp...>& t, FUNCT funct, std::ostream& os=std::cout)
{
  funct(std::get<I>(t));
  os << ", ";
  print_tuple<1, FUNCT, Tp...>(t,funct);
}
// Print in-between elements:
template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<(I > 0) && (I+1  < sizeof...(Tp)), void>::type
print_tuple(std::tuple<Tp...>& t, FUNCT funct, std::ostream& os=std::cout)
{
  funct(std::get<I>(t));
  os << ", ";
  print_tuple<I + 1, FUNCT, Tp...>(t,funct);
}

/* Some useful printing functionals:
 */
struct PrintFunctional {
  const char quote;
  std::ostream& out;
  void operator() (bool  b)        const {out << std::boolalpha << b;};
  void operator() (int   i)        const {out << i;};
  void operator() (float f)        const {out << f;};
  void operator() (const std::string& s) const {out << quote << s << quote;};
  void operator() (const std::optional<std::string>& opt) const {
    if(opt.has_value())
      //out << quote << opt.value() << quote;
      this->operator()(opt.value());
    else
      out << "NULL";
  };
  template<typename T>
  void operator() (const std::optional<T>& opt) const {out << opt.value_or("NULL");};
  template<typename T>
  void operator() (T t) const {out << t;};
  // Constructor:
  PrintFunctional(std::ostream& o = std::cout, char q = '\"') : out(o), quote(q) {};
};
struct PrintSQLFunctional : public PrintFunctional {
  sql_escaper<char> an_escaper;
  using PrintFunctional::operator();
  using PrintFunctional::out;
  using PrintFunctional::quote;
  void operator() (const std::string& s) const {out << quote << an_escaper.escape(s) << quote;};
  PrintSQLFunctional(std::ostream& o = std::cout, char q = '\'') : PrintFunctional(o,q) {};

};

#endif
