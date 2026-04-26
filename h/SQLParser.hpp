#ifndef SQLPARSER_HPP
#define SQLPARSER_HPP
#include <string>
#include <vector>
#include "AggType.hpp"

using namespace std;

// ------------------- Query condition -------------------
struct Condition {
    string column;
    string value;
    string op; // "=", ">", "<" (for now just "=")
};

// ------------------- Full query representation -------------------
struct Query {
    string tableName;
    vector<Condition> conditions;
    vector<string> operators; // between conditions: AND/OR
    AggType aggregate = AggType::NONE;
    string aggregateColumn;
    bool selectAll = false;
};

// ------------------- SQL Parser -------------------
class SQLParser {
public:
    Query parse(const string& sql);

private:
    // Helpers
    string toUpper(const string& s);
    string trim(const string& s);
    string extractColumn(const string& sql, const string& aggFunc);
    void parseConditions(const string& condPart,
                         vector<Condition>& conditions,
                         vector<string>& operators);
};


#endif