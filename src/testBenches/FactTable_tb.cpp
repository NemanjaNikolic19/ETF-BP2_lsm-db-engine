#include "./../../h/testBenches/FactTable_tb.hpp"
#include <iostream>

using namespace std;

void testFactTable() {
    try {
        cout << "===== FactTable Testbench =====" << endl;

        // Load schema
        string schemaFileName = "additionalFiles/schema1.txt";
        TableSchema schema = parseSchemaFile(schemaFileName);

        FactTable table(schema);

        /*
        // Example rows (assume schema: Sales(ID, Country*, Year*, Product, Revenue, Quantity))
        Row r1 = {"1", {"Serbia", "2024"}, {"Laptop", "5000", "12"}};
        Row r2 = {"2", {"USA", "2024"}, {"Phone", "7000", "20"}};
        Row r3 = {"3", {"Serbia", "2023"}, {"Tablet", "3000", "8"}};

        // Insert rows
        table.insertRow(r1);
        table.insertRow(r2);
        table.insertRow(r3);

        cout << "\n--- After insertion ---" << endl;
        table.printAllRows();

        // Delete a row
        table.deleteRow("1");
        cout << "\n--- After deletion of ID=1 ---" << endl;
        table.printAllRows();

        // Re-insert deleted row
        table.insertRow(r1);
        cout << "\n--- After re-inserting ID=1 ---" << endl;
        table.printAllRows();*/

        
        // Import from file test (optional: create a sample file)
        string importFile = "./additionalFiles/sales_data.txt"; // adjust path
        cout << "\n--- Importing rows from file ---" << endl;
        table.importFromFile(importFile);
        table.printAllRows();

        cout << "===== End of FactTable Testbench =====\n" << endl;

        // --- Test getRowById BEFORE deletion ---
        cout << "\n--- Test getRowById BEFORE deletion ---" << endl;

        vector<string> testIds = {"1", "5", "10", "100"}; // last one doesn't exist
        for (const auto& id : testIds) {
            Row* r = table.getRowById(id);
            if (r) {
                cout << "RowId " << id << " found: ";
                cout << "IndexedValues: ";
                for (auto& val : r->indexedValues) cout << val << " ";
                cout << " | FactValues: ";
                for (auto& val : r->factValues) cout << val << " ";
                cout << endl;
            } else {
                cout << "RowId " << id << " not found." << endl;
            }
        }

        // --- Test deletion of rowId = 5 ---
        cout << "\n--- Deleting rowId = 5 ---" << endl;
        if (table.deleteRow("5")) {
            cout << "RowId 5 deleted successfully." << endl;
        } else {
            cout << "RowId 5 deletion failed." << endl;
        }

        // --- Test getRowById AFTER deletion ---
        cout << "\n--- Test getRowById AFTER deletion ---" << endl;
        for (const auto& id : testIds) {
            Row* r = table.getRowById(id);
            if (r) {
                cout << "RowId " << id << " found: ";
                cout << "IndexedValues: ";
                for (auto& val : r->indexedValues) cout << val << " ";
                cout << " | FactValues: ";
                for (auto& val : r->factValues) cout << val << " ";
                cout << endl;
            } else {
                cout << "RowId " << id << " not found." << endl;
            }
        }

    } catch (exception& e) {
        cerr << "FactTable Testbench Error: " << e.what() << endl;
    }
}
