#ifndef ESCAPER_H
#define ESCAPER_H

/* An escaper is a class whose objects turn strings
   into other strings where certain characters have been escaped.
   You could:
   (1) Feed them a list of characters to be backslash-escaped (good enough for making C-strings), or
   (2) Specify a substitution string for each special character (as map_escaper<CH> does).
       This approach includes substituting "\c" for a character "c"
   NOTE:
   (!) Objects of class escaper<> and its child map_escaper<> do not contain a string
   TODO
   [ ] Conversion of space characters (\n, and so on) by json_escaper is not well understood
   [ ] Conversion between different UNICODE notations has not been implemented yet.
       A fully generic escaper would require:
       - a Finate State Machine (FSM), and/or
       - a Regular Expression Engine
       Possibly, it should be renamed as '{RegEx|FSM}_string_transformer'
 */
#include <initializer_list>
#include <iostream>
#include <map>
#include <string>
#include <utility>


template <typename CH = char>
class escaper {
public:
  typedef std::basic_string<CH> string_t;
  virtual void     escape(const string_t& in, string_t & out) const = 0;
  virtual string_t escape(const string_t& in) const;
};

/* map_escaper<> is a non-abstract class
   whose implementation hinges on a map from a char to a string ('ch_to_str')
 * Derived classes may define
     static constexpr std::initializer_list<CH,STRING> il{...}
   and implement a default constructor that calls
     : map_escaper<>(std::initializer_list<> il)
 * This approach enables reuse of 'il'
 */
template <typename CH = char>
class map_escaper : public escaper<CH> {
public:
  typedef map_escaper<CH> map_escaper_t; // itself
  typedef std::basic_string<CH> string_t;
  typedef std::pair<CH,string_t> pair_t;
  typedef std::basic_ostream<CH> ostream_t;
  //
  std::map<CH,string_t> ch_to_str;
  //
  void     add(CH c, const string_t& s);
  void     escape(const string_t& in, string_t & out) const override;
  string_t escape(const string_t& in) const override;
  ostream_t& insert(ostream_t& o, const string_t& str) const;
  // Constructor(s) and destructor:
  map_escaper() = default;
  map_escaper(std::initializer_list<pair_t> il);
};

template <typename CH = char>
class xml_escaper : public map_escaper<CH> {
public:
  typedef map_escaper<CH> map_escaper_t;
  using map_escaper_t::string_t, typename map_escaper_t::pair_t;
  static constexpr std::initializer_list<pair_t> il{
    {'&', "&amp;"},
    {'\'', "&apos;"},
    {'\"', "&quot;"},
    {'<', "&lt;"},
    {'>', "&gt;"}
  };
  xml_escaper() : map_escaper_t(il) {};
}; // class xml_escaper<>

template <typename CH = char>
class sql_escaper : public map_escaper<CH> {
public:
  typedef map_escaper<CH> map_escaper_t;
  using map_escaper_t::string_t, typename map_escaper_t::pair_t;
  static constexpr std::initializer_list<pair_t> il{
    {'\'', "\'\'"}
  };
  sql_escaper() : map_escaper_t(il) {};
};


/* Class json_escaper<> is implemented just like its siblings xml_escaper<> and sql_escaper<>
 * NOTE that a lot of escaping is effected!
 * JSON Required Escapes:
   • Double quote (") → \"
   • Backslash (\) → \\
   • Newline / Line feed → \n
   • Carriage return → \r
   • Tab → \t
   • Backspace → \b
   • Form feed → \f
   • Other control characters (U+0000 to U+001F) → \u00XX (4-digit hex code)
   Optional Escapes
   • Forward slash (/) → \/ (optional, sometimes used to avoid </script> issues in HTML)
   • Other Unicode characters → \uXXXX (not required in valid UTF-8 JSON, though supported)
   (Note: Single quotes ' and non-control characters like accents or emojis do not need escaping in JSON strings.) For quick testing, you can also paste raw text into JSONLint Escape to see how it gets formatted.
 */
template <typename CH = char>
class json_escaper : public map_escaper<CH> {
public:
  typedef map_escaper<CH> map_escaper_t;
  using map_escaper_t::string_t, typename map_escaper_t::pair_t;
  static constexpr std::initializer_list<pair_t> il{
    {'\"', R"(\")"},
    {'\\', R"(\\)"},
    {'\n', R"(\n)"},
    {'\r', R"(\r)"},
    {'\t', R"(\t)"},
    {'\b', R"(\b)"},
    {'\f', R"(\f)"},
    {'\\', R"(\\)"},
    {'/',  R"(\/)"} // optional
  };
  json_escaper() : map_escaper_t(il) {};
};


#ifndef ESCAPER_CPP
#include "escaper.cpp"
#endif

#endif
