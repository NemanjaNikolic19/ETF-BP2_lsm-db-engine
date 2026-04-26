#ifndef QUERY_HPP
#define QUERY_HPP
#include <string>
#include <vector>
#include "AggType.hpp"

using namespace std;


// ------------------- Query condition -------------------
struct Condition {
    string column;
    string value;
    string op;  // "=" only for now
};

// ------------------- Postfix‐token element -------------------
struct WhereElem {
    bool      isOp;    // true if this is "AND"/"OR"
    Condition cond;    // valid when isOp==false
    string    oper;    // "AND" or "OR" when isOp==true
};

// ------------------- Full query representation -------------------
struct Query {
    string                tableName;
    vector<Condition>     conditions;
    vector<string>        operators;      // AND/OR between flat conditions
    AggType               aggregate   = AggType::NONE;
    string                aggregateColumn;
    bool                  selectAll   = false;

    // New field: postfix‐encoded WHERE (honors parentheses)
    vector<WhereElem>     wherePostfix;
};


#endif