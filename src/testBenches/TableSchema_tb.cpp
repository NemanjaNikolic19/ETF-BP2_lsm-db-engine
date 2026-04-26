#include "./../../h/testBenches/TableSchema_tb.hpp"
#include <iostream>

using namespace std;

void testTableSchema() {
    try {
        cout << "===== TableSchema Testbench =====" << endl;

        string schemaFileName = "additionalFiles/schema1.txt"; // adjust path
        TableSchema schema = parseSchemaFile(schemaFileName);

        cout << "Table name: " << schema.tableName << "\n";
        cout << "ID column: " << schema.idColumn << "\n";

        cout << "Indexed columns: ";
        for (const auto& c : schema.indexedColumns) cout << c << " ";
        cout << "\n";

        cout << "Fact columns: ";
        for (const auto& c : schema.factColumns) cout << c << " ";
        cout << "\n";

        cout << "===== End of TableSchema Testbench =====\n" << endl;

    } catch (exception& e) {
        cerr << "TableSchema Testbench Error: " << e.what() << endl;
    }
}
