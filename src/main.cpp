#include <iostream>
#include "./../h/TableSchema.hpp"
#include "./../h/FactTable.hpp"
#include "./../h/LSMTree.hpp"
#include "./../h/SQLParser.hpp"
#include "./../h/DatabaseManager.hpp"

#include "./../h/testBenches/FactTable_tb.hpp"
#include "./../h/testBenches/TableSchema_tb.hpp"
#include "./../h/testBenches/LSMTree_tb.hpp"
#include "./../h/testBenches/complexSearch_tb.hpp"
#include "./../h/testBenches/aggregate_tb.hpp"
#include "./../h/testBenches/SQLParser_tb.hpp"
#include "./../h/testBenches/DatabaseManager_tb.hpp"
#include "./../h/testBenches/DatabaseManagerWithFiles_tb.hpp"

using namespace std;

int main(){
    // -------------------------
    // Run TableSchema tests
    // -------------------------
    //testTableSchema();   // uncomment to run

    // -------------------------
    // Run FactTable tests
    // -------------------------
    //testFactTable();     // uncomment to run

    // -------------------------
    // Run LSMTree tests
    // -------------------------
    //testLSMTree();       // uncomment to run

    // -------------------------
    // Run FactTable::complexSearch tests
    // -------------------------
    //testComplexSearch();       // uncomment to run

    // -------------------------
    // Run FactTable::aggregate tests
    // -------------------------
    //testFactTableAggregates();       // uncomment to run

    // -------------------------
    // Run SQLParser tests
    // -------------------------
    //SQLParserTestbench::run();       // uncomment to run

    
    // -------------------------
    // Run DatabaseManager tests
    // -------------------------
    //runDatabaseManagerTestbench();       // uncomment to run

    // -------------------------
    // Run DatabaseManager now with implemented I/O tests
    // -------------------------
    runDatabaseManagerWithFilesTestbench();       // uncomment to run

    return 0;
}