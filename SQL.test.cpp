#ifndef SQL_H
#include "SQL.h"
#endif

#include <vector>
#include <initializer_list>

/* A table should implement a virtual inserter member function (as CSV, say)
   possibly based on a record::operator<<(std::ostream&) inserter
 * A standalone_table<INT,FLOAT> class (as an array of records) should enforce constraints:
   - uniqueness
   - not-null-ness
   - types
 * A SQL_table<INT,FLOAT> class should enforce constraint:
   - foreign keys
   and should keep a simple or compound
   - primary key
 * it should delete non-SQL inserters
 */
template <typename REC,
          typename I = signed int,
          typename F = float,
          template <typename T> typename VECTOR = std::vector
          >
class standalone_table {
public:
  const record_description<I,F> & rec_desc;
  VECTOR<REC> records;
  //
  standalone_table() = delete;
  standalone_table(const record_description<I,F> & rd) : rec_desc(rd) {};
  standalone_table(const record_description<I,F> & rd, std::initializer_list<REC> il)
  : rec_desc(rd), records(il.begin(), il.end())
  {};
};

int main() {

  MySQL_database MyFarmingDB("farming");

  MyFarmingDB.create(std::cout);
  MyFarmingDB.open(std::cout);

  std::cout << std::endl;

  MyFarmingDB.suspend_constraints(std::cout);

  std::cout << std::endl;

  MyFarmingDB.restore_constraints(std::cout);

  std::cout << std::endl;

  MyFarmingDB.drop(std::cout);

  std::cout << std::endl;

  return 0;
}
