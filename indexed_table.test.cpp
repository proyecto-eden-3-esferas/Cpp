/* File "indexed_table.test.cpp"
 * A table interface should be based on a primary key or first index.
 * Therefore, it should be implemented
 * as a std::map or std::unordered_map from a key to a tuple
 */

#include <initializer_list>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>


#ifndef INDEXED_TABLE_H
#include "indexed_table.h"
#endif


#include <iostream>
using namespace std;

int main() {

  indexed_table<int,std::string, float> isftable0({"anInt", "aString", "aFloat"});
  indexed_table<int,std::string, float> isftable1({"anInt", "aString", "aFloat"},
                                                  {{9,"nine", 8.99}, {10, "ten", 9.99}}
                                                 );
  cout << "indexed_table<int,std::string, float> has arity: " << indexed_table<int,std::string, float>::arity << endl;
  isftable0.emplace_back(4, "relevant records", 2.54);
  cout << "isftable0 contains " << isftable0.size() << " record(s).\n";
  cout << "isftable1 contains " << isftable1.size() << " record(s).\n";

  return 0;
}
