#ifndef SQL_H
#define SQL_H

// For printing std::tuples<ARGS...>'s:
#ifndef TUPLE_ITERATION_H
#include "tuple_iteration.h"
#endif

// To be used in the not so short term:
#ifndef RECORD_DESCRIPTION_H
#include "record_description.h"
#endif

/* Class SQL_database is the parent or ancestor of
   class MySQL_database, SQLite_database, etc..
 * SQL_database might be made to hold tables,
   which are implemented in "indexed_table.h|cpp"
 * It might well define:
     template <typename ... ARGS>
     static void SQL_database::insert(std::string_view tablename,
                                      std::tuple<ARGS...> & tuple);
   by drawing on functionality in "tuple_iteration.h|cpp"
 *
 *
 */

class SQL_database {
public:
  typedef std::string string_t;
  //
  string_t name;
  virtual void create(std::ostream& o) const;
  virtual void   drop(std::ostream& o) const;
  virtual void   show(std::ostream& o) const;
  virtual void   open(std::ostream& o) const;
  virtual void read(std::ostream& o, std::string_view filename) const = 0;
  virtual void suspend_constraints(std::ostream& o) const {} = 0;
  virtual void restore_constraints(std::ostream& o) const {} = 0;
  /*
  */
  // Constructor(s) and destructor:
  SQL_database(std::string_view n) : name(n) {};
};

void SQL_database::create(std::ostream& o) const {
  o << "CREATE DATABASE IF NOT EXISTS " << name << ";\n";
};
void SQL_database::drop(std::ostream& o) const {
  o << "DROP DATABASE IF EXISTS " << name << ";\n";
};
void SQL_database::show(std::ostream& o) const {
  o << "SHOW DATABASES;\n";
};
void SQL_database::open(std::ostream& o) const {
  o << "USE DATABASE " << name << ";\n";
};

class MySQL_database : public SQL_database {
public:
  typedef std::string string_t;
  using SQL_database::name;
  //
  void create(std::ostream& o) const override;
  void   drop(std::ostream& o) const override;
  void   show(std::ostream& o) const override;
  void   open(std::ostream& o) const override;
  void read(std::ostream& o, std::string_view filename) const override;
  /* You may want to suspend constraints before INSERT-ion,
   * and restore constraints said constraints after INSERT-ion */
  void suspend_constraints(std::ostream& o) const override;
  void restore_constraints(std::ostream& o) const override;
  //
  MySQL_database(std::string_view n) : SQL_database(n) {};
};
// Implementations of member functions in MySQL_database:
void MySQL_database::create(std::ostream& o) const {
  o << "CREATE SCHEMA IF NOT EXISTS " << name << ";\n";
};
void MySQL_database::drop(std::ostream& o) const {
  o << "DROP SCHEMA IF EXISTS " << name << ";\n";
};
void MySQL_database::show(std::ostream& o) const {
  o << "SHOW DATABASES;\n";
};
void MySQL_database::open(std::ostream& o) const {
  o << "USE " << name << ";\n";
};
void MySQL_database::read(std::ostream& o, std::string_view filename) const {
  o << "SOURCE " << filename << " ;\n";
};

void MySQL_database::suspend_constraints(std::ostream& o) const {
  o << "SET NAMES utf8mb4;\n\
SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0;\n\
SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0;\n\
SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='TRADITIONAL';\n\
SET @old_autocommit=@@autocommit;\n\
SET AUTOCOMMIT=0\n";
};
void MySQL_database::restore_constraints(std::ostream& o) const {
  o << "SET SQL_MODE=@OLD_SQL_MODE;\n\
SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS;\n\
SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS;\n\
SET autocommit=@old_autocommit;\n";
};


class SQLite_database : public SQL_database {
public:
  typedef std::string string_t;
  using SQL_database::name;
  //
  void open(std::ostream& o) const override;
  void show(std::ostream& o) const override;
  void read(std::ostream& o, std::string_view filename) const override;
  /* You may want to suspend constraints before INSERT-ion,
   * and restore constraints said constraints after INSERT-ion */
  void suspend_constraints(std::ostream& o) const override;
  void restore_constraints(std::ostream& o) const override;
  //
  SQLite_database(std::string_view n) : SQL_database(n) {};
};
void SQLite_database::open(std::ostream& o) const {
  o << ".open " << name << " \n";
};
void SQLite_database::show(std::ostream& o) const {
  o << ".databases\n";
};
void SQLite_database::read(std::ostream& o, std::string_view filename) const {
  o << ".read " << filename << '\n';
};

void SQLite_database::suspend_constraints(std::ostream& o) const {
  o << "pragma ignore_check_constraints = 1;\n";
};
void SQLite_database::restore_constraints(std::ostream& o) const {
  o << "pragma ignore_check_constraints = 0;\n";
};

#endif
