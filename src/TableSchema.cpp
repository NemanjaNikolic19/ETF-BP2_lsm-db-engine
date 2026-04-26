#include "TableSchema.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>


TableSchema parseSchemaFile(const string &filename) {
    ifstream file(filename);

    if(!file.is_open()){
        throw runtime_error("Cannot open schema file");
    }

    string line;

    getline(file, line);
    file.close();

    TableSchema schema;

    // Table name
    size_t parenPos = line.find('(');
    schema.tableName = line.substr(0, parenPos);
    schema.tableName.erase(remove_if(schema.tableName.begin(), schema.tableName.end(), ::isspace), schema.tableName.end());

    // Column names and their allegiance
    size_t start    = parenPos +1;
    size_t end      = line.find(')',start);
    string cols     = line.substr(start, end-start);

    // Local variable for columns processing
    stringstream ss(cols);
    string col;
    bool idAssigned = false;

    while(getline(ss,col,',')){
        // Trim both spaces and tabs
        col.erase(0, col.find_first_not_of(" \t"));
        col.erase(col.find_last_not_of(" \t")+1);

        if (!idAssigned && (col == "ID" || col == "Id" || col == "id")) {
            schema.idColumn = col;
            idAssigned = true;
            continue;
        }

        if(!col.empty() && col.back() == '*'){
            col.pop_back(); // Removing '*'
            // trim again after removing *
            col.erase(0, col.find_first_not_of(" \t"));
            col.erase(col.find_last_not_of(" \t")+1);

            schema.indexedColumns.push_back(col);
        } else {
            schema.factColumns.push_back(col);
        }
    }

    return schema;
}