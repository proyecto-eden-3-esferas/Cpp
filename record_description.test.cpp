/* Test compilation unit 'record_description' */



#ifndef RECORD_DESCRIPTION_H
#include "record_description.h"
#endif

typedef signed int int_t;
typedef      float float_t;
typedef field_description<int_t,float_t> field_description_t;

field_description_t srd0("aNAME");
typedef typename field_description_t::extractor_visitor extractor_visitor;

#include <iostream>
using namespace std;

int main() {

  /* Define a visitor to print a field_description::variant_t.
   * Then print it.
   */
  extractor_visitor sev0;
  field_description_t::variant_t sv0("Hello!");

  std::visit(sev0, sv0);


  return 0;
}
