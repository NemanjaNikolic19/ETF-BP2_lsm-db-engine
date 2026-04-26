#include "./../h/DatabaseManager.hpp"
#include <stdexcept>
#include <algorithm>
#include <numeric>
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

static void trim(std::string& s) {
    const char* ws = " \t\n\r";
    s.erase(0, s.find_first_not_of(ws));
    s.erase(s.find_last_not_of(ws) + 1);
}

void DatabaseManager::addTable(const FactTable& table) {
    auto name = table.getSchema().tableName;
    tables.insert_or_assign(name, table);
}

QueryResult DatabaseManager::executeQuery(const Query &query) {
    // 1) Find the table
    auto it = tables.find(query.tableName);
    if (it == tables.end()) {
        throw runtime_error("Table not found: " + query.tableName);
    }
    FactTable &table = it->second;

    // 2) Determine rows to operate on
    vector<Row> selectedRows;

    if (query.selectAll) {
        // Full table scan: call complexSearch with empty conditions
        selectedRows = table.complexSearch({}, {});
    } else if (!query.conditions.empty()) {
        // Prepare column/value pairs and operators
        vector<pair<string, string>> colsAndValues;
        vector<string> operators;
        for (size_t i = 0; i < query.conditions.size(); ++i) {
            const auto &cond = query.conditions[i];
            colsAndValues.emplace_back(cond.column, cond.value);
            if (i < query.conditions.size() - 1) {
                operators.push_back(query.operators[i]);
            }
        }

        // Search with AND/OR logic
        selectedRows = table.complexSearch(colsAndValues, operators);
    }

    // 3) Fill result
    QueryResult result;
    result.rows = selectedRows;

    // 4) Apply aggregate if requested
    if (query.aggregate != AggType::NONE) {
        result.aggregateValue = table.aggregate(selectedRows, query.aggregateColumn, query.aggregate);
    }

    return result;
}

// Parse & execute a single SQL statement
QueryResult DatabaseManager::executeSQL(const string& sql) {
    SQLParser parser;
    Query q = parser.parse(sql);
    return executeQuery(q);
}

// Parse & execute a batch of SQL statements
vector<QueryResult> DatabaseManager::executeSQL(const vector<string>& sqls) {
    SQLParser parser;
    vector<QueryResult> results;
    results.reserve(sqls.size());

    for (const auto& stmt : sqls) {
        Query q = parser.parse(stmt);
        results.push_back(executeQuery(q));
    }
    return results;
}

// Read semicolon-delimited SQL from file, parse & execute each
vector<pair<string, QueryResult>> DatabaseManager::executeSQLFile(const string& sqlFilePath) {
    //--- 1) Read the entire SQL file into a single string
    ifstream in(sqlFilePath);
    if (!in.is_open())
        throw runtime_error("Cannot open SQL file: " + sqlFilePath);

    string content((istreambuf_iterator<char>(in)),
                    istreambuf_iterator<char>());
    in.close();

    //--- 2) Split on ';' and execute each non-empty statement
    vector<pair<string, QueryResult>> batch;
    size_t pos = 0;
    while (pos < content.size()) {
        auto semi = content.find(';', pos);
        if (semi == string::npos) break;

        string stmt = content.substr(pos, semi - pos);
        trim(stmt);
        if (!stmt.empty()) {
            batch.emplace_back(stmt, executeSQL(stmt));
        }
        pos = semi + 1;
    }

    //--- 3) Prepare output file path: replace .sql with _result.txt
    auto dot = sqlFilePath.find_last_of('.');
    string base = (dot == string::npos) ? sqlFilePath : sqlFilePath.substr(0, dot);
    string resultPath = base + "_result.txt";

    //--- 4) Open the result file and mirror the console output
    ofstream out(resultPath);
    if (!out.is_open()) {
        cerr << "[WARN] Could not open result file: " << resultPath << "\n";
    } else {
        for (auto &pair : batch) {
            const auto &sql = pair.first;
            const auto &res = pair.second;

            out << "SQL> " << sql << "\n";

            if (res.isAggregate()) {
                out << "-> Aggregate: "
                    << res.aggregateValue.value() << "\n\n";
            } else {
                out << "-> Rows (" << res.rows.size() << "):\n";
                for (auto &row : res.rows) {
                    out << "   ID=" << row.id;
                    for (auto &v : row.indexedValues)
                        out << ", " << v;
                    for (auto &v : row.factValues)
                        out << ", " << v;
                    out << "\n";
                }
                out << "\n";
            }
        }
        out.close();
        cout << "[INFO] Written SQL results to " << resultPath << "\n";
    }

    return batch;
}

void DatabaseManager::importTablesFromConfig(const string& cfgPath, int memtableSize) {
    ifstream cfg(cfgPath);
    if (!cfg.is_open()) {
        throw runtime_error("Cannot open config file: " + cfgPath);
    }

    string line;
    while (getline(cfg, line)) {
        // Trim whitespace
        if (line.empty() || line.front() == '#')
            continue;

        // Split on comma
        istringstream iss(line);
        string schemaFile, dataFile;
        if (!getline(iss, schemaFile, ',') ||
            !getline(iss, dataFile)) {
            cerr << "[WARN] Bad config line: " << line << endl;
            continue;
        }

        // Trim both ends
        auto trim = [&](string& s) {
            const char* ws = " \t\r\n";
            s.erase(0, s.find_first_not_of(ws));
            s.erase(s.find_last_not_of(ws) + 1);
        };
        trim(schemaFile);
        trim(dataFile);

        // Parse schema, build table, import data, init indexes, add
        try {
            TableSchema schema = parseSchemaFile(schemaFile);
            FactTable table(schema);

            table.importFromFile(dataFile);
            table.initializeIndexes(memtableSize);

            addTable(table);
            cout << "[INFO] Loaded table '" 
                 << schema.tableName << "' from '" 
                 << schemaFile << "' & '" << dataFile << "'\n";
        } catch (exception& e) {
            cerr << "[ERROR] Failed to load " 
                 << schemaFile << ": " << e.what() << endl;
        }
    }
}
