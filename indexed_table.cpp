#ifndef INDEXED_TABLE_CPP
#define INDEXED_TABLE_CPP

#ifndef INDEXED_TABLE_H
#include "indexed_table.h"
#endif

/*
template <typename... ARGS>
void indexed_table<ARGS...>::
*/

template <typename... ARGS>
void indexed_table<ARGS...>::sql_insert(std::ostream& o, const tuple_t& t) const {};
template <typename... ARGS>
void indexed_table<ARGS...>::sql_insert(std::ostream& o, index_t i) const {};
template <typename... ARGS>
void indexed_table<ARGS...>::sql_insert(std::ostream& o) const {};

template <typename... ARGS>
template <typename T>
std::size_t indexed_table<ARGS...>::get_hash(const std::optional<T>& o) const {
  if ( o.has_value() )
    return std::hash<T>(o.value());
  else
    return 0;
};

template <typename... ARGS>
template <typename T>
std::size_t indexed_table<ARGS...>::get_index(T t, index_t i) const { // UNIMPLEMENTED
  return 0;
};

template <typename... ARGS>
void indexed_table<ARGS...>::make_index(index_t n) {}; // UNIMPLEMENTED

// Implementation of constructors (and destructor)

template <typename... ARGS>
indexed_table<ARGS...>::indexed_table(string_view_t nm) : name(nm) {};

template <typename... ARGS>
indexed_table<ARGS...>::indexed_table(string_view_t nm,
                std::initializer_list<string_t> il)
    : name(nm)
    {
      int i=0;
      for(const auto & n : il) {
        colnames.at(i) = n;
        ++i;
      }
    };

template <typename... ARGS>
indexed_table<ARGS...>::indexed_table(string_view_t nm,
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
