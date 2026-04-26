#ifndef DATABASEMANAGERWITHFILES_TB_HPP
#define DATABASEMANAGERWITHFILES_TB_HPP

#include <vector>
#include <string>
#include "../DatabaseManager.hpp"
#include "../QueryResult.hpp"

using namespace std;

// Runs the SQL-File import + execution test.
// Reads additionalFiles/queries.sql, executes each statement,
// writes results to additionalFiles/queries_result.txt,
// and prints everything to stdout.
void runDatabaseManagerWithFilesTestbench();

#endif // DATABASEMANAGERWITHFILES_TB_HPP