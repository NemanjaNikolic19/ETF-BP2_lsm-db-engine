#include "./../../h/testBenches/aggregate_tb.hpp"

void testFactTableAggregates() {
    try {
        cout << "===== FactTable Aggregates Testbench =====" << endl;

        // Load schema
        string schemaFileName = "additionalFiles/schema1.txt"; // adjust path
        TableSchema schema = parseSchemaFile(schemaFileName);

        FactTable table(schema);

        // Import rows from file
        string importFile = "additionalFiles/sales_data.txt";
        table.importFromFile(importFile);

        table.printAllRows();

        // Test 1: SUM of Revenue for Country="Serbia"
        cout << "\n[Test 1] SUM(Revenue) WHERE Country='Serbia'" << endl;
        vector<pair<string,string>> filter = { {"Country","Serbia"} };
        vector<string> ops = {}; // AND by default
        vector<Row> rows = table.complexSearch(filter, ops);
        double sumRevenue = table.aggregate(rows, "Revenue", AggType::SUM);
        cout << "SUM(Revenue) = " << sumRevenue << " (Expected: 1000 + 1200 + 1500 + 1200 = 4900)" << endl;

        // Test 2: AVG of Quantity for Year="2024"
        cout << "\n[Test 2] AVG(Quantity) WHERE Year='2024'" << endl;
        filter = { {"Year","2024"} };
        rows = table.complexSearch(filter, ops);
        double avgQuantity = table.aggregate(rows, "Quantity", AggType::AVG);
        cout << "AVG(Quantity) = " << avgQuantity << " (Expected: 26.5)" << endl;

        // Test 3: MIN of Revenue for Product="Laptop"
        cout << "\n[Test 3] MIN(Revenue) WHERE Product='Laptop'" << endl;
        filter = { {"Product","Laptop"} };
        rows = table.complexSearch(filter, ops);
        double minRevenue = table.aggregate(rows, "Revenue", AggType::MIN);
        cout << "MIN(Revenue) = " << minRevenue << " (Expected: 1500)" << endl;

        // Test 4: MAX of Quantity for Country="USA"
        cout << "\n[Test 4] MAX(Quantity) WHERE Country='USA'" << endl;
        filter = { {"Country","USA"} };
        rows = table.complexSearch(filter, ops);
        double maxQuantity = table.aggregate(rows, "Quantity", AggType::MAX);
        cout << "MAX(Quantity) = " << maxQuantity << " (Expected: 30)" << endl;

        // Test 5: COUNT of rows for Country="Brazil" OR Year="2023"
        cout << "\n[Test 5] COUNT(*) WHERE Country='Brazil' OR Year='2023'" << endl;
        filter = { {"Country","Brazil"}, {"Year","2023"} };
        ops = {"OR"}; // first operator OR
        rows = table.complexSearch(filter, ops);
        size_t countRows = table.aggregate(rows, "Quantity", AggType::COUNT); // COUNT ignores column
        cout << "COUNT = " << countRows << " (Expected: 10)" << endl;

        cout << "\n===== End of FactTable Aggregates Testbench =====" << endl;

    } catch (exception& e) {
        cerr << "FactTable Aggregates Testbench Error: " << e.what() << endl;
    }
}