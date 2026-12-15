#ifndef INDEXED_TABLE_H
#define INDEXED_TABLE_H

/* Class indexed_table<ARGS> declares:
   - a tuple from ARGS
   - a indexable sequence (std::vector) of tuples
   - a vector of names, each matching one of ARGS
 * It implicitly implements a integer self-incrementing primary key
   as tuples / records are stored in an indexable container (std::vector)
 * TODO
   [ ] write/code print_as_INSERT(std::ostream& o, std::string_view tablename)
   [ ] accept/refuse NULL values
   [ ] monitor duplicate column values
   [ ] make member variables protected or private
       (after getters and setters have been provided)
   [ ] make fieldnames.size() == number of ARGS (arity)
       by trimming 'fieldnames'
   [ ] add map<STRING,INDEX> 'fieldname_to_index' from field name to its tuple index
   [ ] add a container of additional indexes
       as maps from a given field value to its index or indeces.
       Since this is a daunting task,
       What about a container of std::map<                    HASHEDVALUE,INDEX>?
       What about one        big std::map<FIELDNAME, std::map<HASHEDVALUE,INDEX>?
       What about calling the latter 'indeces'?
 */
template <typename... ARGS>
class indexed_table {
public:
  typedef unsigned int index_t;
  typedef std::tuple<ARGS...> tuple_t;
  typedef std::string string_t;

  static constexpr std::size_t arity = sizeof... (ARGS); // number of columns

  std::vector<tuple_t> indexed_vector;
  std::vector<string_t>   fieldnames;

  std::size_t size() const {return indexed_vector.size();};
  void emplace_back (ARGS&&... args) {indexed_vector.emplace_back(args...);};
        tuple_t& operator[] (index_t idx)       {return indexed_vector[idx];};
  const tuple_t& operator[] (index_t idx) const {return indexed_vector[idx];};
  void make_index(index_t n) {}; // UNIMPLEMENTED

  // Constructor(s) and destructor:
  indexed_table() = default;
  indexed_table(std::initializer_list<string_t> il) : fieldnames(il.begin(), il.end()) {};
  indexed_table(std::initializer_list<string_t> nil, std::initializer_list<tuple_t> til)
  : fieldnames(nil.begin(), nil.end()),
    indexed_vector(til.begin(), til.end())
    {};
};

#ifndef SEPARATE_COMPILATION
#ifndef INDEXED_TABLE_CPP
#include "indexed_table.cpp"
#endif
#endif

#endif
