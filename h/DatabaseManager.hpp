#ifndef DATABASEMANAGER_HPP
#define DATABASEMANAGER_HPP
#include "FactTable.hpp"
#include "SQLParser.hpp"
#include "QueryResult.hpp"
#include "TableSchema.hpp"
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

class DatabaseManager {
private:
    unordered_map<string, FactTable> tables; // table name -> table

public:
    void addTable(const FactTable& table);

    QueryResult executeQuery(const Query& q);

    // Convenience: parse & run a single SQL string
    QueryResult executeSQL(const string& sql);
    // Convenience: parse & run multiple SQL statements
    vector<QueryResult> executeSQL(const vector<string>& sqls);
    // Read semicolon-delimited SQL from file and execute each
    vector<pair<string, QueryResult>> executeSQLFile(const string& sqlFilePath);

    void importTablesFromConfig(const std::string& configFilePath, int memtableSize = 1000);
};

#endif  