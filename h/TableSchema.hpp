#ifndef TABLESCHEMA_H
#define TABLESCHEMA_H

#include <string>
#include <vector>

using namespace std;

struct TableSchema {
    string tableName;
    string idColumn;                 // the ID column (unique identifier)
    vector<string> indexedColumns;   // columns marked with *
    vector<string> factColumns;      // all others (except ID)
};

TableSchema parseSchemaFile(const string& filename);

#endif