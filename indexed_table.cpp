#ifndef INDEXED_TABLE_CPP
#define INDEXED_TABLE_CPP

#ifndef INDEXED_TABLE_H
#include "indexed_table.h"
#endif

/*
template <typename FLOAT, typename INT, typename... ARGS>
void indexed_table<FLOAT,INT,ARGS...>::
*/

template <typename FLOAT, typename INT, typename... ARGS>
void indexed_table<FLOAT,INT,ARGS...>::sql_insert(std::ostream& o, const tuple_t& t) const {
  o << "INSERT INTO " << name << " VALUES(";
  print_tuple(t, myPrintSQLFunctional, o);
  o << ");\n";
};
template <typename FLOAT, typename INT, typename... ARGS>
void indexed_table<FLOAT,INT,ARGS...>::sql_insert(std::ostream& o, index_t i) const {
  sql_insert(o,indexed_vector[i]);
};
template <typename FLOAT, typename INT, typename... ARGS>
void indexed_table<FLOAT,INT,ARGS...>::sql_insert(std::ostream& o) const {
  for(const auto& row: indexed_vector)
    sql_insert(o,row);
};

template <typename FLOAT, typename INT, typename... ARGS>
template <typename T>
std::size_t indexed_table<FLOAT,INT,ARGS...>::get_hash(const std::optional<T>& o) const {
  if ( o.has_value() )
    return std::hash<T>(o.value());
  else
    return 0;
};

template <typename FLOAT, typename INT, typename... ARGS>
template <typename T>
std::size_t indexed_table<FLOAT,INT,ARGS...>::get_index(T t, index_t i) const { // UNIMPLEMENTED
  return 0;
};

template <typename FLOAT, typename INT, typename... ARGS>
void indexed_table<FLOAT,INT,ARGS...>::make_index(index_t n) {}; // UNIMPLEMENTED

// Implementation of constructors (and destructor)

template <typename FLOAT, typename INT, typename... ARGS>
indexed_table<FLOAT,INT,ARGS...>::indexed_table(string_view_t nm) : name(nm) {};

template <typename FLOAT, typename INT, typename... ARGS>
indexed_table<FLOAT,INT,ARGS...>::indexed_table(string_view_t nm,
                std::initializer_list<string_t> il)
    : name(nm)
    {
      int i=0;
      for(const auto & n : il) {
        colnames.at(i) = n;
        ++i;
      }
    };

template <typename FLOAT, typename INT, typename... ARGS>
indexed_table<FLOAT,INT,ARGS...>::indexed_table(string_view_t nm,
                std::initializer_list<string_t> nil,
                std::initializer_list<tuple_t> til)
    : name(nm), indexed_vector(til.begin(), til.end())
    {
      int i=0;
      for(const auto & n : nil) {
        colnames.at(i) = n;
        ++i;
      }
    };


#endif
