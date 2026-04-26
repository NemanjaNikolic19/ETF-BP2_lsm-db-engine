#include "../h/LSMTree.hpp"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <set>
#include <algorithm>
#include <cmath>
#include <tuple>
#include <unordered_set>
#include "LSMTree.hpp"

namespace fs = std::filesystem;
using namespace std;

// private methods ----------------------------------------------------------------------------------------------------------------------
size_t LSMTree::levelCapacity(int levelIndex) const {
    size_t cap = capacity;
    for (int i = 0; i < levelIndex; i++) {
        cap *= 3;
    }
    return cap;
}

// Merge buffer with a given level
void LSMTree::mergeWithLevel(const string& folderPath, vector<tuple<string,string,string>>& buffer, int targetLevel, const string& baseFolderPath) {
    // Create folder for this column if it doesn't exist
    string columnFolder = baseFolderPath + "/" + columnName + "_L";
    if (!fs::exists(columnFolder)) {
        fs::create_directory(columnFolder);
    }

    // File for this level
    string fileName = columnFolder + "/level" + to_string(targetLevel) + ".txt";

    vector<tuple<string,string,string>> existing;
    if (fs::exists(fileName)) {
        ifstream inFile(fileName);
        string line;
        while(getline(inFile,line)){
            stringstream ss(line);
            string key, rowId, op;
            getline(ss, key, ',');
            getline(ss, rowId, ',');
            getline(ss, op, ',');
            existing.emplace_back(key, rowId, op);
        }
        inFile.close();
    }

    // Merge buffer + existing
    vector<tuple<string,string,string>> merged;
    merged.reserve(buffer.size() + existing.size());
    merged.insert(merged.end(), buffer.begin(), buffer.end());
    merged.insert(merged.end(), existing.begin(), existing.end());

    // Deletetion of duplicates
    sort(merged.begin(), merged.end());
    merged.erase(unique(merged.begin(), merged.end()), merged.end()); // deduplicate

    // Removing records that has both I and D (deletion)
    // Remove tuples where both "I" and "D" exist for same rowId
    std::set<std::string> idsToRemove;
    std::map<std::string, std::set<std::string>> rowIdGroups;

    // Group third elements by rowId (second element)
    for (const auto& t : merged) {
        rowIdGroups[std::get<1>(t)].insert(std::get<2>(t));
    }

    // Mark rowIds where both "I" and "D" exist
    for (const auto& [rowId, ops] : rowIdGroups) {
        if (ops.count("I") && ops.count("D")) {
            idsToRemove.insert(rowId);
        }
    }

    // Remove all tuples with these rowIds
    merged.erase(
        std::remove_if(merged.begin(), merged.end(),
            [&](const auto& t) {
                return idsToRemove.count(std::get<1>(t));
            }),
        merged.end()
    );

    // Write back to file
    ofstream outFile(fileName, ios::trunc);
    for (auto& p : merged) {
        outFile << get<0>(p) << "," << get<1>(p) << "," << get<2>(p) << "\n";
    }
    outFile.close();

    // Update level size
    levelSizes[targetLevel] = merged.size();
    cout << "[INFO] Level " << targetLevel << " for column '" << columnName
         << "' now has " << merged.size() << " entries." << endl;

    // Check if this level exceeded capacity
    if (merged.size() > levelCapacity(targetLevel)) {
        cout << "[INFO] Level " << targetLevel << " exceeded capacity. Flushing to level " << (targetLevel+1) << endl;
        mergeWithLevel(folderPath, merged, targetLevel+1, baseFolderPath);
        // Clear this level after pushing up
        ofstream clearFile(fileName, ios::trunc);
        clearFile.close();
        levelSizes[targetLevel] = 0;
    }
}


// public methods ----------------------------------------------------------------------------------------------------------------------
LSMTree::LSMTree(const string& colName, size_t cap)
    : columnName(colName), capacity(cap), entryCount(0), level(0) {}

void LSMTree::putRecord(const string& key, const string& rowId, const string& indexType) {
    if (entryCount >= capacity) {
        cout << "[INFO] Level 0 full for column '" << columnName
             << "', Flushing to disk." << endl;
        flushToDisk("./additionalFiles");   // flush into files folder
    }
    memtable[key].push_back(make_pair(rowId,indexType));
    entryCount++;
}

void LSMTree::insertRecord(const string &key, const string &rowId){
    putRecord(key, rowId, "I");
}

void LSMTree::deleteRecord(const string &rowId){
    putRecord("null", rowId, "D");
}

vector<string> LSMTree::search(const string& key, const string& baseFolderPath) const {
    unordered_map<string, unordered_set<string>> rowOps; // rowId -> {I,D}

    // 1) Collect from memtable
    auto it = memtable.find(key);
    if (it != memtable.end()) {
        for (const auto& p : it->second) {
            rowOps[p.first].insert(p.second); // p.first=rowId, p.second=op
        }
    }

    // 2) Collect from all level files
    string columnFolder = baseFolderPath + "/" + columnName + "_L";
    if (fs::exists(columnFolder)) {
        int maxLevel = 0;
        for (auto& [lvl, sz] : levelSizes) {
            if (sz > 0 && lvl > maxLevel) maxLevel = lvl;
        }

        for (int lvl = 1; lvl <= maxLevel; ++lvl) {
            string fileName = columnFolder + "/level" + to_string(lvl) + ".txt";
            if (!fs::exists(fileName)) continue;

            ifstream inFile(fileName);
            string line;
            while (getline(inFile, line)) {
                stringstream ss(line);
                string fKey, rowId, op;
                getline(ss, fKey, ',');
                getline(ss, rowId, ',');
                getline(ss, op, ',');

                if (fKey == key) {
                    rowOps[rowId].insert(op);
                }
            }
            inFile.close();
        }
    }

    // 3) Apply filtering rules
    vector<string> result;
    for (auto& [rowId, ops] : rowOps) {
        if (ops.count("I") && !ops.count("D")) {
            result.push_back(rowId);
        }
        // else: skip (either deleted or never inserted)
    }

    return result;
}



void LSMTree::printMemtable() const {
    cout << "Memtable (tree) for column '" << columnName << "':" << endl;
    for (const auto& entry : memtable) {
        cout << "  " << entry.first << " -> ";
        for (const auto& pair : entry.second) {
            cout << pair.first << " ";
        }
        cout << endl;
    }
}

void LSMTree::flushToDisk(const string &baseFolderPath) {
    // Prepare buffer from L0
    vector<tuple<string,string,string>> buffer;
    for (const auto& entry : memtable) {
        for (const auto& pair : entry.second) {
            buffer.emplace_back(entry.first, pair.first, pair.second);
        }
    }

    // Sort buffer by (key,rowId)
    sort(buffer.begin(), buffer.end());

    // Start merging into L1
    int targetLevel = 1;
    mergeWithLevel(baseFolderPath, buffer, targetLevel, baseFolderPath);

    memtable.clear();
    entryCount = 0;
}


