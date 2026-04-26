#include "./../../h/testBenches/LSMTree_tb.hpp"
#include <iostream>

using namespace std;

void testLSMTree() {
    try {
        cout << "===== LSMTree Testbench =====" << endl;

        LSMTree countryIndex("Country", 3);

        // --- Test A: Memtable search should return rowIds, not ops ---
        cout << "\n[TEST A] Insert rows into memtable" << endl;
        countryIndex.insertRecord("Serbia", "1");
        countryIndex.insertRecord("USA", "2");

        vector<string> res1 = countryIndex.search("Serbia", "./additionalFiles");
        cout << "Search Serbia (expect: 1): ";
        for (auto& id : res1) cout << id << " ";
        cout << endl;

        // --- Test B: Tombstone visibility in memtable ---
        cout << "\n[TEST B] Insert tombstone for Serbia:1" << endl;
        countryIndex.putRecord("Serbia", "1", "D"); // simulate FactTable deleteRow

        vector<string> res2 = countryIndex.search("Serbia", "./additionalFiles");
        cout << "Search Serbia (expect: empty): ";
        for (auto& id : res2) cout << id << " ";
        cout << endl;

        // --- Test C: Flush + Merge removes (I,D) pair ---
        cout << "\n[TEST C] Flush to disk, then check file contents" << endl;
        countryIndex.flushToDisk("./additionalFiles");

        vector<string> res3 = countryIndex.search("Serbia", "./additionalFiles");
        cout << "Search Serbia after flush (expect: empty): ";
        for (auto& id : res3) cout << id << " ";
        cout << endl;

        // --- Insert additional data to force flush ---
        cout << "\n[TEST D] Insert more rows to force flush + merge" << endl;
        countryIndex.insertRecord("Germany", "3");
        countryIndex.insertRecord("France", "4");
        countryIndex.insertRecord("Spain", "5"); // triggers flush

        vector<string> res4 = countryIndex.search("Germany", "./additionalFiles");
        cout << "Search Germany (expect: 3): ";
        for (auto& id : res4) cout << id << " ";
        cout << endl;

        cout << "\n===== End of Testbench =====" << endl;

    } catch (exception& e) {
        cerr << "LSMTree Testbench Error: " << e.what() << endl;
    }
}
