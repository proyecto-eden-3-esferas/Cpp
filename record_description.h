#ifndef RECORD_DESCRIPTION_H
#define RECORD_DESCRIPTION_H

/* This hierarchy of classes stores relational-like database records/mini-docs
 * so as:
   - the better to validate them
   - to output them as an SQL::INSERT statement
   - to store them and to convert them to other formats
 */

#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <map>
#include <memory>
#include <optional>
#include <utility>
#include <variant>
#include <vector>

#include "escaper.h"


/* class simple_field_description<INT,FLOAT>
 - stores the 'quote_char', and
 - provides a visitor for printing a piece of data
 * Otherwise, it does not store any data.
 * TODO:
   [ ] Printing to an std::ostream should rely on
       - "C-string-to-SQL-str" compilation unit, or
       - "escaper" compilation unit
 */
template <typename   INT = signed int,
          typename FLOAT = float >
class simple_field_description {
public:
  typedef std::string string_t;
  typedef std::pair<char,string_t> pair_t;
  typedef std::variant<std::nullptr_t, string_t, INT, FLOAT, bool> variant_t;
  typedef std::optional<variant_t> record_t;
  typedef map_escaper<char> map_escaper_t;
  // Non-static members:
  char quote_char;
  std::unique_ptr<map_escaper_t> map_escaper_ptr;
  //
  struct extractor_visitor;
  // Constructor(s):
  simple_field_description(char q = '\'') : quote_char(q), map_escaper_ptr(new map_escaper_t()) {};
  simple_field_description(char q, std::initializer_list<pair_t> il)
  : quote_char(q),
    map_escaper_ptr(new map_escaper_t(il))
    {};
};

template <typename   INT, typename FLOAT>
struct simple_field_description<INT,FLOAT>::extractor_visitor {
  std::ostream & out;
  char quote_char;
  void operator() (const std::nullptr_t& ptr) { out << "NULL"; };
  void operator() (const std::string&  str) { out << quote_char << str << quote_char; };
  void operator() (  INT i) { out << i; };
  void operator() (FLOAT f) { out << f; };
  void operator() ( bool b) { out << std::boolalpha << b; };
  // Constructor(s):
  extractor_visitor(std::ostream & o = std::cout, char q = '\'') : out(o), quote_char(q) {};
};


/* Class field_description<MAP>
   is good for describing a relational database table/relation's column.
 * Enumeration field_description<MAP>::type
 * NOTE: the first element is NIL instead of NULL,
   which is a reserved C++ word,
 * TODO
   [ ] on-demand automatic generation of ID (compilation unit 'id')
   [ ] use std::optional for possibly-NULL values
   [ ] implement a means of enforcing uniqueness (through std::set or std::unordered_set)
 */
template <typename I = signed int,
          typename F = float>
class field_description : public simple_field_description<I,F> {
protected:
  mutable std::size_t sz;
public:
  typedef simple_field_description<I,F> parent_t;
  using parent_t::variant_t;
  using parent_t:: record_t;
  typedef std::string string_t;
  enum class type       {NIL, BOOL, INT, FLOAT, TEXT, BLOB};
  enum class constraint {UNIQUE, NOT_NULL};
  // constructors and destructor:
  field_description(char q = '\'') : simple_field_description<I,F>(q) {};
};


/* Class record_description<I,F>
   uses its parent (field_description<I,F>)
   - again to store 'quote_char',
   - to use its enum class's ('type' and 'constraint'), and
   - to use ancestor typedef's of variants ('variant_t' and 'record_t')
 *
 */
template <typename I = signed int,
          typename F = float>
class record_description : public field_description<I,F> {
//protected: mutable std::size_t sz;
public:
  typedef std::string string_t;
  typedef field_description<I,F> parent_t;
  using typename parent_t::variant_t;
  using typename parent_t::type;
  typedef std::pair<string_t,type> field_description_t;
  // public member variables:
  std::vector<field_description_t> field_descriptions;
  record_description(char q = '\'') : field_description<I,F>(q) {};
};


/* Class record_layout<I,F,MAP>
   produces the offset of each field in a record.
 * TODO
   [ ] Develop ways of initializing its map member variables on construction
   [ ] Implement as yet pure virtual record_layout<>::get_offset(FIELDNAME);
   [ ] Implement as yet pure virtual record_layout<>::get_offset(INDEX);
 */
template <typename I = signed int,
          typename F = float>
class record_layout : public record_description<I,F> {
public:
  typedef std::string string_t;
  typedef std::size_t index_t;
  typedef std::size_t width_t;
  typedef std::fstream::off_type off_t;
protected:
  std::vector<width_t> field_widths;
  virtual void update_offsets()                         = 0;
public:
  virtual off_t get_offset(std::string_view name) const = 0;
  virtual off_t get_offset(std::size_t       idx) const = 0;
  // Constructor(s) and destructor:
  record_layout(char q = '\'') : record_description<I,F>(q) {};
};

#ifndef RECORD_DESCRIPTION_CPP
#include "record_description.cpp"
#endif

#endif
