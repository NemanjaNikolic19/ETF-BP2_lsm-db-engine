#ifndef FACTTABLE_H
#define FACTTABLE_H

#include <vector>
#include <string>
#include "TableSchema.hpp"
#include "LSMTree.hpp"
#include "AggType.hpp"
#include "Row.hpp"

using namespace std;

class FactTable{
private:
    TableSchema schema;
    vector<Row> rows;

    vector<LSMTree> indexes; // one LSMTree per indexed column

    unordered_map<string, size_t> rowIdToRowNum; // rowId -> row number (index in rows)
    vector<string> rowNumToRowId;               // reverse mapping (optional)

public:
    FactTable(const TableSchema& schema);

    bool insertRow(const Row& row);
    bool deleteRow(const string& id);

    void printAllRows() const;
    void printRowIdToRowNum() const;

    const TableSchema& getSchema() const;

    void importFromFile(const std::string& filename);

    void initializeIndexes(int memtableSize = 1000); 
    vector<LSMTree>& getIndexes() { return indexes; } // optional getter

    Row* getRowById(const string& rowId);

    vector<string> fullScanColumn(const string& column, const string& value) const;

    vector<Row> complexSearch(
        const vector<pair<string,string>>& columnsAndValues, // {column, value}
        const vector<string>& operators                      // "AND" / "OR" between results
    );

    double aggregate(const vector<Row>& rows, const string& factColumn, AggType agg) const;
};

#endif