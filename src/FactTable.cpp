#include "FactTable.hpp"
#include <iostream>
#include <algorithm>
#include <numeric>
#include <fstream>
#include <sstream>
#include <cctype>
#include <locale>
#include <unordered_set>
#include <stdexcept> 

// trim from start (in place)
static inline void ltrim(std::string &s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(),
        [](int ch) { return !std::isspace(ch); }));
}

// trim from end (in place)
static inline void rtrim(std::string &s) {
    s.erase(std::find_if(s.rbegin(), s.rend(),
        [](int ch) { return !std::isspace(ch); }).base(), s.end());
}

// trim from both ends (in place)
static inline void trim(std::string &s) {
    ltrim(s);
    rtrim(s);
}


FactTable::FactTable(const TableSchema &schema): schema(schema) {}

bool FactTable::insertRow(const Row& newRow) {
    if (rowIdToRowNum.count(newRow.id)) return false; // row already exists

    rows.push_back(newRow);
    size_t rowNum = rows.size() - 1;

    rowIdToRowNum[newRow.id] = rowNum;
    rowNumToRowId.push_back(newRow.id);

    // update all indexed columns
    for (size_t i = 0; i < schema.indexedColumns.size(); ++i) {
        if (i < indexes.size() && i < newRow.indexedValues.size()) {
            indexes[i].insertRecord(newRow.indexedValues[i], newRow.id);
        }
    }

    return true;
}

bool FactTable::deleteRow(const string& rowId) {
    auto it = rowIdToRowNum.find(rowId);
    if (it == rowIdToRowNum.end()) return false;

    size_t rowNum = it->second;
    Row& row = rows[rowNum];

    // mark as deleted in indexes
    for (size_t i = 0; i < schema.indexedColumns.size(); ++i) {
        if (i < indexes.size() && i < row.indexedValues.size()) {
            indexes[i].putRecord(row.indexedValues[i], row.id, "D");
        }
    }

    rowIdToRowNum.erase(it);

    // maintain compact rows vector
    if (rowNum != rows.size() - 1) {
        rows[rowNum] = rows.back();
        string lastId = rowNumToRowId.back();
        rows.pop_back();
        rowIdToRowNum[lastId] = rowNum;
        rowNumToRowId[rowNum] = lastId;
        rowNumToRowId.pop_back();
    } else {
        rows.pop_back();
        rowNumToRowId.pop_back();
    }

    return true;
}


void FactTable::printAllRows() const {
    cout << "Table: " << schema.tableName << endl;
    cout << "Rows: " << endl;

    for(const auto &row : rows ){
        cout << schema.idColumn << "=" << row.id << " | ";

        for (size_t i = 0; i < schema.indexedColumns.size(); i++) {
            cout << schema.indexedColumns[i] << "=" << row.indexedValues[i] << " ";
        }
        for (size_t i = 0; i < schema.factColumns.size(); i++) {
            cout << schema.factColumns[i] << "=" << row.factValues[i] << " ";
        }
        cout << endl;
    }
}

void FactTable::printRowIdToRowNum() const {
    cout << "rowId -> rowNum mapping:" << endl;
    for (const auto& pair : rowIdToRowNum) {
        cout << "  " << pair.first << " -> " << pair.second << endl;
    }
}

const TableSchema& FactTable::getSchema() const {
    return schema;
}
void FactTable::importFromFile(const std::string &filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return;
    }

    string line;
    bool headerParsed = false;
    vector<string> headers;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string cell;
        vector<string> values;

        // Split line by tab (or change to ',' if CSV)
        while (getline(ss, cell, ',')) {
            trim(cell);          // <- trim spaces and \r
            values.push_back(cell);
        }

        /*
        cout << "DEBUG: ";
        for (auto &v : values) cout << "[" << v << "] ";
        cout << endl;
        */

        if (!headerParsed) {
            headers = values; // first row is header
            headerParsed = true;
        } else {
            Row row;
            row.id = values[0]; // assume first column = ID

            // fill indexedValues
            for (size_t i = 0; i < schema.indexedColumns.size(); ++i) {
                size_t colIndex = i + 1; // offset by 1 because ID is first
                if (colIndex < values.size()) {
                    row.indexedValues.push_back(values[colIndex]);
                } else {
                    row.indexedValues.push_back(""); // default empty
                }
            }

            // fill factValues
            for (size_t i = 0; i < schema.factColumns.size(); ++i) {
                size_t colIndex = 1 + schema.indexedColumns.size() + i;
                if (colIndex < values.size()) {
                    row.factValues.push_back(values[colIndex]);
                } else {
                    row.factValues.push_back(""); // default empty
                }
            }

            insertRow(row);
        }
    }

    file.close(); 

    initializeIndexes(3);
}

void FactTable::initializeIndexes(int memtableSize) {
    indexes.clear();

    for (size_t colIdx = 0; colIdx < schema.indexedColumns.size(); ++colIdx) {
        LSMTree tree(schema.indexedColumns[colIdx], memtableSize);

        for (const auto& row : rows) {
            tree.insertRecord(row.indexedValues[colIdx], row.id);
        }

        indexes.push_back(tree);
    }
}

Row* FactTable::getRowById(const string& rowId) {
    auto it = rowIdToRowNum.find(rowId);
    if (it == rowIdToRowNum.end()) return nullptr;
    return &rows[it->second];
}

vector<string> FactTable::fullScanColumn(const string &column, const string &value) const {
    vector<string> matchedIds;

    // Check if column is ID, indexed, or fact
    if (column == schema.idColumn) {
        for (const auto& row : rows) {
            if (row.id == value) matchedIds.push_back(row.id);
        }
        return matchedIds;
    }

    auto itIndexed = find(schema.indexedColumns.begin(), schema.indexedColumns.end(), column);
    if (itIndexed != schema.indexedColumns.end()) {
        size_t colIdx = itIndexed - schema.indexedColumns.begin();
        for (const auto& row : rows) {
            if (colIdx < row.indexedValues.size() && row.indexedValues[colIdx] == value) {
                matchedIds.push_back(row.id);
            }
        }
        return matchedIds;
    }

    auto itFact = find(schema.factColumns.begin(), schema.factColumns.end(), column);
    if (itFact != schema.factColumns.end()) {
        size_t colIdx = itFact - schema.factColumns.begin();
        for (const auto& row : rows) {
            if (colIdx < row.factValues.size() && row.factValues[colIdx] == value) {
                matchedIds.push_back(row.id);
            }
        }
        return matchedIds;
    }

    // Unknown column
    cerr << "[WARN] Column '" << column << "' not found in schema" << endl;
    return {};
}

vector<Row> FactTable::complexSearch(const vector<pair<string, string>> &columnsAndValues, const vector<string> &operators) {
    // if no predicates, return all rows
    if (columnsAndValues.empty()) {
        // copy and sort by ID or insertion order
        auto all = rows;
        sort(all.begin(), all.end(), [&](auto &a, auto &b){
            return stoi(a.id) < stoi(b.id);
        });
        return all;
    }

    vector<unordered_set<string>> results;

    // 1) Collect rowIds per column-value pair
    for (const auto& cv : columnsAndValues) {
        auto itIndexed = find(schema.indexedColumns.begin(), schema.indexedColumns.end(), cv.first);
        vector<string> resIds;
        if (itIndexed != schema.indexedColumns.end()) {
            size_t colIdx = itIndexed - schema.indexedColumns.begin();
            resIds = indexes[colIdx].search(cv.second, "./additionalFiles");
        } else {
            // Full scan for ID or fact columns
            resIds = fullScanColumn(cv.first, cv.second);
        }

        unordered_set<string> resSet(resIds.begin(), resIds.end());
        results.push_back(std::move(resSet));
    }

    // 2) Combine sets according to operators (left-to-right)
    if (results.empty()) return {}; // no conditions

    unordered_set<string> combined = results[0];

    for (size_t i = 1; i < results.size(); ++i) {
        const string& op = operators[i-1];
        unordered_set<string> nextSet = results[i];
        unordered_set<string> temp;

        if (op == "AND") {
            for (const auto& id : combined) {
                if (nextSet.count(id)) temp.insert(id);
            }
        } else if (op == "OR") {
            temp = combined;
            temp.insert(nextSet.begin(), nextSet.end());
        } else {
            cerr << "[WARN] Unknown operator: " << op << ", skipping" << endl;
            temp = combined; // keep previous
        }
        combined = std::move(temp);
    }

    // 3) Convert rowIds to actual Rows using rowIdToRowNum
    vector<Row> finalRows;
    for (const auto& rowId : combined) {
        auto it = rowIdToRowNum.find(rowId);
        if (it != rowIdToRowNum.end()) {
            finalRows.push_back(rows[it->second]);
        }
    }

    // Sort final rows by rowNum (insertion order) or by ID
    sort(finalRows.begin(), finalRows.end(), [&](const Row& a, const Row& b) {
        // Alternatively: return rowIdToRowNum[a.id] < rowIdToRowNum[b.id]; // sort by insertion order
        return stoi(a.id) < stoi(b.id); // sort lexicographically by ID
    });

    return finalRows;
}

double FactTable::aggregate(const vector<Row>& rows, const string& factColumn, AggType agg) const {
    // Special‐case COUNT: just return the number of rows
    if (agg == AggType::COUNT) {
        return static_cast<double>(rows.size());
    }
    
    // Find index of factColumn
    auto it = find(schema.factColumns.begin(), schema.factColumns.end(), factColumn);
    if (it == schema.factColumns.end()) {
        throw runtime_error("Fact column not found: " + factColumn);
    }
    size_t colIdx = distance(schema.factColumns.begin(), it);

    if (rows.empty()) return 0.0;

    vector<double> values;
    for (const auto& row : rows) {
        values.push_back(stod(row.factValues[colIdx]));
    }

    switch (agg) {
        case AggType::SUM:
            return accumulate(values.begin(), values.end(), 0.0);
        case AggType::AVG:
            return accumulate(values.begin(), values.end(), 0.0) / values.size();
        case AggType::MIN:{
            
            for (size_t i = 0; i < values.size(); ++i) {
                std::cout << values[i] << " ";
            }
            std::cout << std::endl;
            return *min_element(values.begin(), values.end());
        }
        case AggType::MAX:
            return *max_element(values.begin(), values.end());
        case AggType::COUNT:
            return static_cast<double>(values.size());
        default:
            throw runtime_error("Unknown aggregation type");
    }
}