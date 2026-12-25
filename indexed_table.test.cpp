/* File "indexed_table.test.cpp"
 * A table interface should be based on a primary key or first index.
 * Therefore, it should be implemented
 * as a std::map or std::unordered_map from a key to a tuple
 */



#ifndef INDEXED_TABLE_H
#include "indexed_table.h"
#endif


#include <iostream>
#include <string>
using namespace std;

typedef float float_t;
typedef   int   int_t;

int main() {

  indexed_table<float_t,int_t, int_t,std::string,float_t> isftable0("table0", {"theInt", "theString", "theFloat"});
  indexed_table<float_t,int_t, int_t,std::string,float_t> isftable1("table1", { "anInt",   "aString",   "aFloat"},
                                                  {{9,"nine", 8.99}, {10, "ten", 9.99}}
                                                 );
  cout << "indexed_table<int,std::string, float> has arity: " << indexed_table<float_t,int_t, int_t,std::string,float_t>::arity << endl;
  isftable0.emplace_back(4, "relevant records", 2.54);
  cout << "isftable0 contains " << isftable0.size() << " record(s).\n";
  cout << "isftable1 contains " << isftable1.size() << " record(s).\n";
  cout << "Print \'isftable1\' records as SQL INSERT elements:\n";
  isftable1.sql_insert(cout);

  return 0;
}
