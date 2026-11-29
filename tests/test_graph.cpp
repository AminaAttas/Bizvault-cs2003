#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ==================== HashTable (for fingerprint dedup) ====================

struct FingerprintEntry {
    unsigned long long hash;
    int docId;
    FingerprintEntry* next;
    FingerprintEntry(unsigned long long h, int id) {
        hash = h;
        docId = id;
        next = 0;
    }
};

class HashTable {
public:
    static const int NUM_BUCKETS = 128;
    FingerprintEntry* buckets[NUM_BUCKETS];
    int count;

    HashTable() {
        for (int i = 0; i < NUM_BUCKETS; ++i) buckets[i] = 0;
        count = 0;
    }
    ~HashTable() {
        for (int i = 0; i < NUM_BUCKETS; ++i) {
            FingerprintEntry* cur = buckets[i];
            while (cur != 0) {
                FingerprintEntry* n = cur->next;
                delete cur;
                cur = n;
            }
        }
    }

    int bucketIndex(unsigned long long h) const {
        return (int)(h % NUM_BUCKETS);
    }

    // FNV-1a hash of a string
    unsigned long long computeHash(const string& data) const {
        unsigned long long h = 1469598103934665603ULL;
        for (int i = 0; i < (int)data.length(); ++i) {
            h ^= (unsigned char)data[i];
            h *= 1099511628211ULL;
        }
        return h;
    }

    // Returns existing docId if duplicate, -1 if new (and inserts it)
    int insertOrFind(const string& data, int docId) {
        unsigned long long h = computeHash(data);
        int idx = bucketIndex(h);
        FingerprintEntry* cur = buckets[idx];
        while (cur != 0) {
            if (cur->hash == h && cur->docId != docId) {
                return cur->docId;
            }
            cur = cur->next;
        }
        FingerprintEntry* entry = new FingerprintEntry(h, docId);
        entry->next = buckets[idx];
        buckets[idx] = entry;
        ++count;
        return -1;
    }

    bool containsDoc(int docId) {
        for (int i = 0; i < NUM_BUCKETS; ++i) {
            FingerprintEntry* cur = buckets[i];
            while (cur != 0) {
                if (cur->docId == docId) return true;
                cur = cur->next;
            }
        }
        return false;
    }

    int size() const { return count; }
};

// ==================== RefGraph (adjacency list + BFS/DFS) ====================

struct EdgeNode {
    int to;
    EdgeNode* next;
    EdgeNode(int t) { to = t; next = 0; }
};

class RefGraph {
public:
    int numDocs;
    EdgeNode** adjList;
    int capacity;

    RefGraph(int cap) {
        capacity = cap > 0 ? cap : 16;
        numDocs = 0;
        adjList = new EdgeNode*[capacity];
        for (int i = 0; i < capacity; ++i) adjList[i] = 0;
    }
    ~RefGraph() {
        for (int i = 0; i < capacity; ++i) {
            EdgeNode* cur = adjList[i];
            while (cur != 0) {
                EdgeNode* n = cur->next;
                delete cur;
                cur = n;
            }
        }
        delete[] adjList;
    }

    void grow() {
        int newCap = capacity * 2;
        EdgeNode** bigger = new EdgeNode*[newCap];
        for (int i = 0; i < newCap; ++i) bigger[i] = 0;
        for (int i = 0; i < capacity; ++i) bigger[i] = adjList[i];
        delete[] adjList;
        adjList = bigger;
        capacity = newCap;
    }

    void addDoc(int docId) {
        if (docId >= capacity) {
            while (docId >= capacity) grow();
        }
        if (docId >= numDocs) numDocs = docId + 1;
    }

    void addReference(int from, int to) {
        if (from >= capacity || to >= capacity) {
            while (from >= capacity || to >= capacity) grow();
        }
        if (from >= numDocs) numDocs = from + 1;
        if (to >= numDocs) numDocs = to + 1;

        EdgeNode* edge = new EdgeNode(to);
        edge->next = adjList[from];
        adjList[from] = edge;
    }

    // BFS: returns all docs reachable from `start` (excluding start itself)
    vector<int> bfsRelated(int start) {
        vector<int> result;
        if (start >= numDocs) return result;

        vector<bool> visited;
        for (int i = 0; i < numDocs; ++i) visited.push_back(false);

        vector<int> queue;
        queue.push_back(start);
        visited[start] = true;

        int head = 0;
        while (head < (int)queue.size()) {
            int cur = queue[head++];
            EdgeNode* e = adjList[cur];
            while (e != 0) {
                if (!visited[e->to]) {
                    visited[e->to] = true;
                    queue.push_back(e->to);
                    if (e->to != start) result.push_back(e->to);
                }
                e = e->next;
            }
        }
        return result;
    }

    // DFS (recursive): returns max depth of reference chain from start
    int dfsMaxDepth(int start) {
        if (start >= numDocs) return 0;
        vector<bool> visited;
        for (int i = 0; i < numDocs; ++i) visited.push_back(false);
        return dfsHelper(start, visited);
    }

    int dfsHelper(int node, vector<bool>& visited) {
        visited[node] = true;
        int maxChildDepth = 0;
        EdgeNode* e = adjList[node];
        while (e != 0) {
            if (!visited[e->to]) {
                int d = dfsHelper(e->to, visited);
                if (d > maxChildDepth) maxChildDepth = d;
            }
            e = e->next;
        }
        return 1 + maxChildDepth;
    }

    // Count total edges
    int edgeCount() const {
        int total = 0;
        for (int i = 0; i < numDocs; ++i) {
            EdgeNode* e = adjList[i];
            while (e != 0) { ++total; e = e->next; }
        }
        return total;
    }

    int docCount() const { return numDocs; }
};

// ==================== TESTS ====================

int passed = 0;
int failed = 0;

void check(bool cond, const char* msg) {
    if (cond) ++passed;
    else { ++failed; cout << "FAIL: " << msg << "\n"; }
}

void testHash() {
    HashTable table;
    check(table.size() == 0, "hash empty");

    int r1 = table.insertOrFind("hello world", 1);
    check(r1 == -1, "hash first insert new");
    check(table.size() == 1, "hash size 1");

    int r2 = table.insertOrFind("hello world", 2);
    check(r2 == 1, "hash duplicate detected");

    int r3 = table.insertOrFind("different content", 3);
    check(r3 == -1, "hash different content new");
    check(table.size() == 2, "hash size 2");

    int r4 = table.insertOrFind("hello world", 3);
    check(r4 == 1, "hash dup returns first id");

    check(table.containsDoc(1), "hash contains doc 1");
    check(table.containsDoc(3), "hash contains doc 3");
    check(!table.containsDoc(99), "hash not contains 99");

    // Same content computed twice -> same hash
    unsigned long long h1 = table.computeHash("test");
    unsigned long long h2 = table.computeHash("test");
    check(h1 == h2, "hash deterministic");

    unsigned long long h3 = table.computeHash("TEST");
    check(h1 != h3, "hash different for different case");

    cout << "HashTable done\n";
}

void testGraphBasic() {
    RefGraph g(8);
    g.addDoc(0);
    g.addDoc(1);
    g.addDoc(2);
    g.addDoc(3);

    g.addReference(0, 1);
    g.addReference(0, 2);
    g.addReference(1, 3);
    g.addReference(2, 3);

    check(g.docCount() == 4, "graph docs 4");
    check(g.edgeCount() == 4, "graph edges 4");

    cout << "Graph basic done\n";
}

void testBFS() {
    RefGraph g(8);
    // 0 -> 1, 0 -> 2, 1 -> 3, 2 -> 4
    g.addReference(0, 1);
    g.addReference(0, 2);
    g.addReference(1, 3);
    g.addReference(2, 4);

    vector<int> related = g.bfsRelated(0);
    check(related.size() == 4, "bfs reaches 4 docs");

    bool found1 = false, found2 = false, found3 = false, found4 = false;
    for (int i = 0; i < (int)related.size(); ++i) {
        if (related[i] == 1) found1 = true;
        if (related[i] == 2) found2 = true;
        if (related[i] == 3) found3 = true;
        if (related[i] == 4) found4 = true;
    }
    check(found1, "bfs found 1");
    check(found2, "bfs found 2");
    check(found3, "bfs found 3");
    check(found4, "bfs found 4");

    // isolated doc
    vector<int> isolated = g.bfsRelated(5);
    check(isolated.size() == 0, "bfs isolated empty");

    cout << "BFS done\n";
}

void testDFS() {
    RefGraph g(8);
    // Chain: 0 -> 1 -> 2 -> 3
    g.addReference(0, 1);
    g.addReference(1, 2);
    g.addReference(2, 3);

    int depth = g.dfsMaxDepth(0);
    check(depth == 4, "dfs chain depth 4");

    int depthFrom2 = g.dfsMaxDepth(2);
    check(depthFrom2 == 2, "dfs from 2 depth 2");

    int depthLeaf = g.dfsMaxDepth(3);
    check(depthLeaf == 1, "dfs leaf depth 1");

    // isolated node
    int depthIso = g.dfsMaxDepth(7);
    check(depthIso == 0, "dfs out of range 0");

    cout << "DFS done\n";
}

void testCycle() {
    RefGraph g(8);
    // 0 -> 1 -> 2 -> 0 (cycle)
    g.addReference(0, 1);
    g.addReference(1, 2);
    g.addReference(2, 0);

    vector<int> related = g.bfsRelated(0);
    check(related.size() == 2, "cycle bfs finds 2");

    int depth = g.dfsMaxDepth(0);
    check(depth >= 1 && depth <= 3, "cycle dfs terminates");

    cout << "Cycle done\n";
}

int main() {
    cout << "=== Member C tests ===\n";
    testHash();
    testGraphBasic();
    testBFS();
    testDFS();
    testCycle();
    cout << "\nPassed: " << passed << ", Failed: " << failed << "\n";
    return (failed == 0) ? 0 : 1;
}