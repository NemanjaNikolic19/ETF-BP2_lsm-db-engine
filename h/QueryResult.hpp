#ifndef QUERYRESULT_HPP
#define QUERYRESULT_HPP
#include "AggType.hpp"
#include <vector>
#include <optional>
#include <string>
#include "Row.hpp"
using namespace std;


struct QueryResult {
    // Case 1: raw rows (SELECT *)
    vector<Row> rows;

    // Case 2: single aggregate result
    optional<double> aggregateValue;
    optional<AggType> aggregateType;
    optional<string> aggregateColumn;

    bool isAggregate() const { return aggregateValue.has_value(); }
};

#endif