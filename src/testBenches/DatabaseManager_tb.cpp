#include "./../../h/testBenches/DatabaseManager_tb.hpp"

void runDatabaseManagerTestbench() {
    cout << "===== DatabaseManager Bulk Import Testbench =====\n";

    DatabaseManager db;
    try {
        // Path is relative to the working directory (e.g., project root)
        db.importTablesFromConfig("additionalFiles/tables.cfg", 3);
        cout << "[INFO] Tables imported successfully.\n";
    }
    catch (const exception &ex) {
        cerr << "[ERROR] importTablesFromConfig failed: " << ex.what() << "\n";
        return;
    }

    // ----------------------------------------
    // Test 1: SELECT * FROM Sales
    // ----------------------------------------
    cout << "\n[Test 1] SELECT * FROM Sales\n";
    Query q1;
    q1.tableName = "Sales";
    q1.selectAll  = true;

    QueryResult res1 = db.executeQuery(q1);
    cout << "Rows returned: " << res1.rows.size() << "\n";

    // Print up to first 5 rows
    for (size_t i = 0; i < res1.rows.size() && i < 5; ++i) {
        const auto &row = res1.rows[i];
        cout << "  ID=" << row.id;
        for (const auto &v : row.indexedValues)
            cout << ", " << v;
        for (const auto &v : row.factValues)
            cout << ", " << v;
        cout << "\n";
    }

    // ----------------------------------------
    // Test 2: SUM(Revenue) WHERE Country='Serbia'
    // ----------------------------------------
    cout << "\n[Test 2] SUM(Revenue) WHERE Country='Serbia'\n";
    Query q2;
    q2.tableName       = "Sales";
    q2.aggregate       = AggType::SUM;
    q2.aggregateColumn = "Revenue";
    q2.conditions      = { {"Country", "Serbia"} };
    // no operators for single condition

    QueryResult res2 = db.executeQuery(q2);
    if (res2.aggregateValue.has_value()) {
        cout << "SUM(Revenue) = " 
             << res2.aggregateValue.value() << "\n";
    } else {
        cout << "[WARN] Aggregate value not set.\n";
    }

    // Test 3: COUNT(*) WHERE Country='Germany'
    cout << "\n[Test 3] COUNT(*) WHERE Country='Germany'\n";
    Query q3;
    q3.tableName       = "Sales";
    q3.aggregate       = AggType::COUNT;
    q3.aggregateColumn = "Quantity";   // COUNT ignores column name
    q3.conditions      = { {"Country","Germany"} };
    QueryResult res3 = db.executeQuery(q3);
    cout << "COUNT(rows) = " << res3.aggregateValue.value() << "\n";

    // Test 4: AVG(Quantity) WHERE Country='USA' AND Year='2024'
    cout << "\n[Test 4] AVG(Quantity) WHERE Country='USA' AND Year='2024'\n";
    Query q4;
    q4.tableName       = "Sales";
    q4.aggregate       = AggType::AVG;
    q4.aggregateColumn = "Quantity";
    q4.conditions      = { {"Country","USA"}, {"Year","2024"} };
    q4.operators       = { "AND" };
    QueryResult res4 = db.executeQuery(q4);
    cout << "AVG(Quantity) = " << res4.aggregateValue.value() << "\n";

    // Test 5: MIN(Revenue) WHERE Product='Tablet'
    cout << "\n[Test 5] MIN(Revenue) WHERE Product='Tablet'\n";
    Query q5;
    q5.tableName       = "Sales";
    q5.aggregate       = AggType::MIN;
    q5.aggregateColumn = "Revenue";
    q5.conditions      = { {"Product","Tablet"} };
    QueryResult res5 = db.executeQuery(q5);
    cout << "MIN(Revenue) = " << res5.aggregateValue.value() << "\n";

    // Test 6: MAX(Quantity) WHERE Year='2023' OR Country='Brazil'
    cout << "\n[Test 6] MAX(Quantity) WHERE Year='2023' OR Country='Brazil'\n";
    Query q6;
    q6.tableName       = "Sales";
    q6.aggregate       = AggType::MAX;
    q6.aggregateColumn = "Quantity";
    q6.conditions      = { {"Year","2023"}, {"Country","Brazil"} };
    q6.operators       = { "OR" };
    QueryResult res6 = db.executeQuery(q6);
    cout << "MAX(Quantity) = " << res6.aggregateValue.value() << "\n";


    cout << "\n===== End of DatabaseManager Testbench =====\n";
}
