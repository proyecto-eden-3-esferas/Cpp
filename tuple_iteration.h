#ifndef TUPLE_ITERATION_H
#define TUPLE_ITERATION_H

/* Functions for iterating through elements of a std::tuple,
   especially for printing its elements separated by commas,
   or whatever else
 * TODO:
   [ ] Write functional PrintSQLdata, which should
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

// Three partial specializations of iterate_tuple(TUPLE,FUNCTIONAL):
template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<I == sizeof...(Tp), void>::type
iterate_tuple(std::tuple<Tp...>& t, FUNCT funct)
{/* do nothing */}

template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<I+1 == sizeof...(Tp), void>::type
iterate_tuple(std::tuple<Tp...>& t, FUNCT funct)
{
  funct(std::get<I>(t));
}

template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<I+1  < sizeof...(Tp), void>::type
iterate_tuple(std::tuple<Tp...>& t, FUNCT funct)
{
  funct(std::get<I>(t));
  iterate_tuple<I + 1, FUNCT, Tp...>(t,funct);
}


// Three partial specializations of iterate_tuple(TUPLE,FUNCTIONAL,OSTREAM):

template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<I == sizeof...(Tp), void>::type
print_tuple(std::tuple<Tp...>& t, FUNCT funct, std::ostream& os=std::cout)
{/* do nothing */}

template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<I+1 == sizeof...(Tp), void>::type
print_tuple(std::tuple<Tp...>& t, FUNCT funct, std::ostream& os=std::cout)
{
  funct(std::get<I>(t));
}

template<std::size_t I = 0, typename FUNCT, typename... Tp>
inline typename std::enable_if<I+1  < sizeof...(Tp), void>::type
print_tuple(std::tuple<Tp...>& t, FUNCT funct, std::ostream& os=std::cout)
{
  funct(std::get<I>(t));
  os << ',';
  print_tuple<I + 1, FUNCT, Tp...>(t,funct);
}

/* Some useful printing functionals:
 */
struct PrintFunctional {
  std::ostream& out;
  void operator() (int   i)        const {out << i;};
  void operator() (float f)        const {out << f;};
  void operator() (std::string& s) const {out << '\"' << s << '\"';};
  PrintFunctional(std::ostream& o = std::cout) : out(o) {};
};

#endif
