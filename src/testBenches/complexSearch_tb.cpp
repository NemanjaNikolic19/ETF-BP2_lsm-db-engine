#include "./../../h/testBenches/complexSearch_tb.hpp"

#include "./../../h/FactTable.hpp"
#include <iostream>

using namespace std;

void testComplexSearch() {
    try {
        cout << "===== FactTable ComplexSearch Testbench =====" << endl;

        // Load schema
        string schemaFileName = "./additionalFiles/schema1.txt";
        TableSchema schema = parseSchemaFile(schemaFileName);

        FactTable table(schema);

        // Import rows from file
        string importFile = "./additionalFiles/sales_data.txt";
        table.importFromFile(importFile);

        // ------------------------- Test 1 -------------------------
        cout << "\n[Test 1] Country=\"Serbia\" AND Year=\"2023\"" << endl;
        vector<pair<string,string>> colsVals1 = {{"Country","Serbia"}, {"Year","2023"}};
        vector<string> ops1 = {"AND"};

        vector<Row> res1 = table.complexSearch(colsVals1, ops1);
        cout << "Returned IDs: ";
        for(auto& row : res1) cout << row.id << " ";
        cout << endl;
        cout << "Expected IDs: 1, 7, 11" << endl;

        // ------------------------- Test 2 -------------------------
        cout << "\n[Test 2] Country=\"USA\" AND Year=\"2024\"" << endl;
        vector<pair<string,string>> colsVals2 = {{"Country","USA"}, {"Year","2024"}};
        vector<string> ops2 = {"AND"};

        vector<Row> res2 = table.complexSearch(colsVals2, ops2);
        cout << "Returned IDs: ";
        for(auto& row : res2) cout << row.id << " ";
        cout << endl;
        cout << "Expected IDs: 6, 8, 9, 12, 13" << endl;

        // ------------------------- Test 3 -------------------------
        cout << "\n[Test 3] Country=\"Brazil\" OR Year=\"2023\"" << endl;
        vector<pair<string,string>> colsVals3 = {{"Country","Brazil"}, {"Year","2023"}};
        vector<string> ops3 = {"OR"};

        vector<Row> res3 = table.complexSearch(colsVals3, ops3);
        cout << "Returned IDs: ";
        for(auto& row : res3) cout << row.id << " ";
        cout << endl;
        cout << "Expected IDs: 1, 3, 5, 7, 10, 11, 14, 15, 16, 17" << endl;

        cout << "\n===== End of Testbench =====" << endl;
        /*
        cout << "\n--- rowIdToRowNum ---" << endl;
        table.printRowIdToRowNum();
        */
    } catch (exception& e) {
        cerr << "ComplexSearch Testbench Error: " << e.what() << endl;
    }
}
