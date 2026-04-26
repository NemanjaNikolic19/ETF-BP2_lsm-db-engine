#include "../../h/testBenches/DatabaseManagerWithFiles_tb.hpp"
#include "../../h/DatabaseManager.hpp"
#include <iostream>
#include <exception>

using namespace std;

// Helper to print one QueryResult to stdout
static void printResult(const string &sql, const QueryResult &res) {
    cout << "\nSQL> " << sql << "\n";
    if (res.isAggregate()) {
        cout << "-> Aggregate: " << res.aggregateValue.value() << "\n";
    } else {
        cout << "-> Rows (" << res.rows.size() << "):\n";
        for (const auto &row : res.rows) {
            cout << "   ID=" << row.id;
            for (const auto &v : row.indexedValues) cout << ", " << v;
            for (const auto &v : row.factValues)    cout << ", " << v;
            cout << "\n";
        }
    }
}

void runDatabaseManagerWithFilesTestbench() {
    cout << "===== DatabaseManagerWithFiles Testbench =====\n";

    DatabaseManager db;
    try {
        // Load all tables listed in tables.cfg
        db.importTablesFromConfig("additionalFiles/tables.cfg", 1000);
    }
    catch (const exception &ex) {
        cerr << "[ERROR] importTablesFromConfig failed: " << ex.what() << "\n";
        return;
    }

    // Execute every SQL in queries.sql, write to queries_result.txt
    auto batch = db.executeSQLFile("additionalFiles/queries.sql");
    cout << "[INFO] SQL-File executed, results written to additionalFiles/queries_result.txt\n";

    // Mirror to stdout
    for (auto &pr : batch) {
        printResult(pr.first, pr.second);
    }

    cout << "\n===== End of DatabaseManagerWithFiles Testbench =====\n";
}