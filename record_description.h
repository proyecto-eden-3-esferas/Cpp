#ifndef RECORD_DESCRIPTION_H
#define RECORD_DESCRIPTION_H

/* This hierarchy of classes stores relational-like database records/mini-docs
 * so as:
   - the better to validate them
   - for a derived class to output them as an SQL::INSERT statement
   - to store them and to convert them to other formats
 * Now, you could understand a relational record as a restriction on a JSON or XML document
 */

#include <fstream> // std::fstream::off_type
#include <initializer_list>
#include <iostream>
#include <string>
#include <string_view>
#include <map>
#include <utility> // std::pair
#include <variant>
#include <vector>

#include "escaper.h"


/* class field_description<INT,FLOAT>
   is good for describing a relational database table/relation's column, and
   provides inner struct 'visitor' for printing a piece of data
   (Otherwise, it does not store any data or state. Or does it?)
 * Enumeration field_description<MAP>::type
 * NOTE: the first element is NIL instead of NULL,
   which is a reserved C++ word,
   NIL/NULL is not a data type...
 * TODO
   [ ] Do store state/data: data type, uniqueness, non-null-ness and max size
   [ ] Then, remove type::NIL
   [ ] Printing to an std::ostream should rely on
       - "C-string-to-SQL-str" compilation unit, or
       - "escaper" compilation unit
   [ ] a 'field' class should generate an ID (compilation unit 'id') automatically on-demand
   [ ] use std::optional for possibly-NULL values
   [ ] a 'table<>' class should enforce uniqueness where required (through std::set or std::unordered_set)
   [ ] move map_escaper<> to a derived class...
   [ ] forward declare:
         table_column<INT,FLOAT, template <typename FIELD> ARRAY>
       and write
         virtual const column_t & get_foreign_key() const;
       on
         std::optional<const column_t &> referenced_column;
 */
template <typename I = signed int,
          typename F = float>
class field_description{
public:
  typedef field_description<I,F> field_description_t;
  typedef std::string string_t;
  typedef std::variant<std::nullptr_t, string_t, I, F, bool> variant_t;
  enum class type       {NIL, BOOL, INT, FLOAT, CHAR, VARCHAR, TEXT, CLOB, BLOB, XML, JSON};
  enum class constraint {UNIQUE, NOT_NULL};
protected:
  // Non-static members:
  string_t name;
  bool unique;
  bool possibly_null;
  std::size_t its_max_size;
public:
  bool              is_unique() const {return unique;};
  bool            may_be_null() const {return possibly_null;};
  std::size_t        max_size() const {return its_max_size;};
  virtual bool is_foreign_key() const {return false;};
  //
  struct extractor_visitor;
  // Constructor(s):
  field_description(std::string_view nm, bool u = false, bool pn = false, std::size_t ms = 0)
  : name(nm), unique(u), possibly_null(pn), its_max_size(ms) {};
};

template <typename   INT, typename FLOAT>
struct field_description<INT,FLOAT>::extractor_visitor {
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


/* Class record_description<I,F> relies on field_description<I,F> for:
   - enum class's ('type' and 'constraint'), and
   - typedef of variants ('variant_t')
   - the types of its container's elements
 */
template <typename I = signed int,
          typename F = float>
class record_description {
public:
  typedef std::string string_t;
  typedef field_description<I,F> field_description_t;
  using typename field_description_t::variant_t;
  using typename field_description_t::type;

  // Member variables and functions:
  std::vector<field_description_t> field_descriptions;
  typedef std::size_t index_t;
  bool        is_unique(index_t idx) const {return field_descriptions[idx].is_unique();};
  bool      may_be_null(index_t idx) const {return field_descriptions[idx].may_be_null();};
  std::size_t  max_size(index_t idx) const {return field_descriptions[idx].max_size();};
  bool   is_foreign_key(index_t idx) const {return field_descriptions[idx].is_foreign_key();};

  // Constructors and destructors:
  record_description() = default;
  record_description(std::initializer_list<field_description_t> il);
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
  record_layout() = default;
};


#ifndef RECORD_DESCRIPTION_CPP
#include "record_description.cpp"
#endif

#endif
