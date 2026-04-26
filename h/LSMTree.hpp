#ifndef LSMTREE_H
#define LSMTREE_H

#include <string>
#include <map>
#include <vector>
#include <tuple>
#include <unordered_map>

using namespace std;

class LSMTree {
private:
    string columnName;                           // column this index belongs to
    map<string, vector<pair<string,string>>> memtable;        // tree-based structure
    size_t capacity;                             // max number of entries (default 1000)
    size_t entryCount;                           // track total inserts
    int level;
    unordered_map<int,size_t> levelSizes;        // number of rows per level

    void mergeWithLevel(const string& filePath, vector<tuple<string,string,string>>& buffer, int targetLevel, const string& baseFolderPath);
    size_t levelCapacity(int levelIndex) const;

public:
    LSMTree(const string& colName, size_t cap = 1000);

    void insertRecord(const string& key, const string& rowId);
    void deleteRecord(const string& rowId);
    void putRecord(const string& key, const string& rowId, const string& indexType);

    vector<string> search(const string& key, const string& folderPath) const;
    void printMemtable() const;

    void flushToDisk(const string& folderPath);
};

#endif
