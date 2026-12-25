#ifndef INDEXED_TABLE_H
#define INDEXED_TABLE_H

#include <array>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

#ifndef TUPLE_ITERATION_H
#include "tuple_iteration.h"
#endif

/* Class indexed_table<ARGS...> holds an indexable container of tuple<ARGS...>
 * It declares:
   - the 'name' of the table
   - a typedef of tuple<ARGS...>
   - a indexable sequence (std::vector) of tuples
   - a vector of names, each matching one of ARGS
 * It implicitly implements a integer self-incrementing primary key
   as tuples / records are stored in an indexable container (std::vector)
 * NOTE: A table column automatically enforces not-nullness
         if its type is T and not std::optional<T>
 * WARNING: The float and integer types have no defaults
            as they are the first template parameters.
 * TODO
   [ ] write/code print_as_INSERT(std::ostream& o, std::string_view tablename)
   [ ] accept/refuse NULL values
   [ ] monitor duplicate column values
   [ ] make member variables protected or private
       (after getters and setters have been provided)
   [ ] make colnames.size() == number of ARGS (arity)
       by trimming 'colnames'
   [ ] add map<STRING,INDEX> 'fieldname_to_index' from field name to its tuple index
   [ ] add a container of additional indexes
       as maps from a given field value to its index or indeces.
       Since this is a daunting task,
       What about a container of std::map<                    HASHEDVALUE,INDEX>?
       What about one        big std::map<FIELDNAME, std::map<HASHEDVALUE,INDEX>?
       What about calling the latter 'indeces'?
 */
template <typename FLOAT,
          typename INT,
          typename... ARGS>
class indexed_table {
public:
  typedef unsigned int index_t;
  typedef std::tuple<ARGS...> tuple_t;
  typedef std::string      string_t;
  typedef std::string_view string_view_t;

  static constexpr std::size_t arity = sizeof... (ARGS); // number of columns

  const string_t name;
  PrintSQLFunctional<FLOAT,INT> myPrintSQLFunctional;
  std::vector<tuple_t> indexed_vector;
  std::array<string_t, sizeof... (ARGS)>   colnames;

  std::size_t size() const {return indexed_vector.size();};
  void    push_back (ARGS&&... args) {indexed_vector.push_back(   args...);};
  void emplace_back (ARGS&&... args) {indexed_vector.emplace_back(args...);};
        tuple_t& operator[] (index_t idx)       {return indexed_vector[idx];};
  const tuple_t& operator[] (index_t idx) const {return indexed_vector[idx];};

  /* The SQL INSERT interface
     relies on "tuple_iteration.h"
   */
  void sql_insert(std::ostream& o, const tuple_t& t) const;
  void sql_insert(std::ostream& o, index_t i) const;
  void sql_insert(std::ostream& o) const;

  /* The index interface within indexed_table<ARGS...>
   */
  std::array<bool, sizeof... (ARGS)>   indexed_cols;
  bool has_index(index_t i) const {return indexed_cols;};
  void make_index(index_t n);                  // UNIMPLEMENTED
  template <typename T>
  std::size_t get_hash(const std::optional<T>& o) const;
  template <typename T>
  std::size_t get_hash(const T& t) const {return std::hash<T>(t);};
  template <typename T>
  std::size_t get_index(T t, index_t i) const; // UNIMPLEMENTED

  // Constructor(s) and destructor:
  indexed_table(string_view_t nm);
  indexed_table(string_view_t nm, std::initializer_list<string_t> il);
  indexed_table(string_view_t nm,
                std::initializer_list<string_t> nil,
                std::initializer_list<tuple_t> til);
};


#ifndef SEPARATE_COMPILATION
#ifndef INDEXED_TABLE_CPP
#include "indexed_table.cpp"
#endif
#endif

#endif
