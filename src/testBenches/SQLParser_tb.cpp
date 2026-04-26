#include "./../../h/testBenches/SQLParser_tb.hpp"

using namespace std;

void SQLParserTestbench::run() {
    SQLParser parser;

    vector<string> testQueries = {
        "SELECT * FROM Sales WHERE Country = 'Serbia' AND Year = '2023'",
        "SELECT SUM(Revenue) FROM Sales WHERE Country = 'USA' OR Year = '2024'",
        "SELECT MIN(Quantity) FROM Sales WHERE Country = 'Germany'",
        "SELECT COUNT(ID) FROM Sales",
        "SELECT AVG(Revenue) FROM Sales WHERE Product = 'Laptop'"
    };

    cout << "===== SQL Parser Testbench =====\n";

    for (size_t i = 0; i < testQueries.size(); i++) {
        cout << "\n[Test " << (i + 1) << "] SQL: " << testQueries[i] << "\n";
        Query q = parser.parse(testQueries[i]);
        printQuery(q);
    }

    cout << "\n===== End of Testbench =====\n";
}

void SQLParserTestbench::printQuery(const Query& q) {
    cout << "Table: " << q.tableName << "\n";
    cout << "Select all: " << (q.selectAll ? "true" : "false") << "\n";

    if (q.aggregate != AggType::NONE) {
        cout << "Aggregate: ";
        switch (q.aggregate) {
            case AggType::SUM:   cout << "SUM"; break;
            case AggType::MIN:   cout << "MIN"; break;
            case AggType::MAX:   cout << "MAX"; break;
            case AggType::COUNT: cout << "COUNT"; break;
            case AggType::AVG:   cout << "AVG"; break;
            default: break;
        }
        cout << "(" << q.aggregateColumn << ")\n";
    }

    if (!q.conditions.empty()) {
        cout << "Conditions:\n";
        for (size_t i = 0; i < q.conditions.size(); i++) {
            cout << "  - " << q.conditions[i].column
                 << " " << q.conditions[i].op
                 << " " << q.conditions[i].value << "\n";
            if (i < q.operators.size()) {
                cout << "    Operator: " << q.operators[i] << "\n";
            }
        }
    }
}
