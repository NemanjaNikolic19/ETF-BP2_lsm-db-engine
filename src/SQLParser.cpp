#include "./../h/SQLParser.hpp"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <iostream>

using namespace std;

// ------------------- Public Parse -------------------
Query SQLParser::parse(const string& sql) {
    Query q;

    string upper = toUpper(sql);

    // Check SELECT part
    if (upper.find("SELECT *") != string::npos) {
        q.selectAll = true;
    } else if (upper.find("SUM(") != string::npos) {
        q.aggregate = AggType::SUM;
        q.aggregateColumn = extractColumn(sql, "SUM");
    } else if (upper.find("MIN(") != string::npos) {
        q.aggregate = AggType::MIN;
        q.aggregateColumn = extractColumn(sql, "MIN");
    } else if (upper.find("MAX(") != string::npos) {
        q.aggregate = AggType::MAX;
        q.aggregateColumn = extractColumn(sql, "MAX");
    } else if (upper.find("COUNT(") != string::npos) {
        q.aggregate = AggType::COUNT;
        q.aggregateColumn = extractColumn(sql, "COUNT");
    } else if (upper.find("AVG(") != string::npos) {
        q.aggregate = AggType::AVG;
        q.aggregateColumn = extractColumn(sql, "AVG");
    }

    // Extract table name
    size_t fromPos = upper.find("FROM");
    size_t wherePos = upper.find("WHERE");

    if (fromPos != string::npos) {
        if (wherePos != string::npos) {
            q.tableName = trim(sql.substr(fromPos + 5, wherePos - (fromPos + 5)));
        } else {
            q.tableName = trim(sql.substr(fromPos + 5));
        }
    }

    // Extract conditions
    if (wherePos != string::npos) {
        string condPart = sql.substr(wherePos + 6);
        parseConditions(condPart, q.conditions, q.operators);
    }

    return q;
}

// ------------------- Helpers -------------------
string SQLParser::toUpper(const string& s) {
    string res = s;
    transform(res.begin(), res.end(), res.begin(),
              [](unsigned char c){ return toupper(c); });
    return res;
}

string SQLParser::trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\n\r");
    size_t end   = s.find_last_not_of(" \t\n\r");
    if (start == string::npos || end == string::npos) return "";
    return s.substr(start, end - start + 1);
}

string SQLParser::extractColumn(const string& sql, const string& aggFunc) {
    size_t start = sql.find(aggFunc + "(");
    if (start == string::npos) return "";
    start += aggFunc.size() + 1; // skip FUNC(
    size_t end = sql.find(")", start);
    if (end == string::npos) return "";
    return trim(sql.substr(start, end - start));
}

void SQLParser::parseConditions(const string& condPart,
                                vector<Condition>& conditions,
                                vector<string>& operators) {
    istringstream iss(condPart);
    string token;

    Condition current;
    while (iss >> token) {
        if (token == "AND" || token == "OR") {
            conditions.push_back(current);
            current = Condition();
            operators.push_back(token);
        } else if (token == "=") {
            current.op = "=";
        } else {
            if (current.column.empty()) {
                current.column = token;
            } else if (current.op == "=") {
                // Remove quotes if present
                if (!token.empty() && token.front() == '\'') token.erase(0, 1);
                if (!token.empty() && token.back() == '\'') token.pop_back();
                current.value = token;
            }
        }
    }
    if (!current.column.empty()) {
        conditions.push_back(current);
    }
}

