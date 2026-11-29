#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
using namespace std;

// ==================== FingerprintTable ====================
struct FpEntry {
    unsigned long long hash;
    int docId;
    FpEntry* next;
    FpEntry(unsigned long long h, int id);
};

class FingerprintTable {
public:
    static const int NB = 128;
    FpEntry* buckets[NB];
    int cnt;

    FingerprintTable();
    ~FingerprintTable();
    unsigned long long hash(const string& s) const;
    int insertOrFind(const string& data, int id);
    void removeEntry(int docId);
};

// ==================== RefGraph ====================
struct EdgeNode {
    int to;
    EdgeNode* next;
    EdgeNode(int t);
};

class RefGraph {
public:
    int numDocs, cap;
    EdgeNode** adj;

    RefGraph(int c);
    ~RefGraph();
    void grow();
    void addRef(int f, int t);
    vector<int> bfs(int start);
    int dfsDepth(int start);
    int dfsH(int n, vector<bool>& vis);
};

#endif