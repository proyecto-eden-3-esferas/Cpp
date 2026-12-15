#ifndef MAPPED_FIELD_DESCRIPTION_H
#define MAPPED_FIELD_DESCRIPTION_H

/* Class 'mapped_field_description<>' is currently not being developed.
 * It arose solely for its parent to move clutter into.
 * It demands includion of <memory> for its std::unique_ptr class...
 */

#ifndef RECORD_DESCRIPTION_H
#include "record_description.h"
#endif

#include <memory> // std::unique_ptr<T>

template <typename   INT, typename FLOAT>
class mapped_field_description : public field_description<INT,FLOAT> {
public:
  typedef std::string string_t;
  typedef std::pair<char,string_t> pair_t;
  typedef map_escaper<char> map_escaper_t;
  std::unique_ptr<map_escaper_t> map_escaper_ptr;
  // Constructor(s):
  mapped_field_description()
  : map_escaper_ptr(new map_escaper_t())
  {};
  mapped_field_description(std::initializer_list<pair_t> il)
  : map_escaper_ptr(new map_escaper_t(il))
  {};
};

#endif
