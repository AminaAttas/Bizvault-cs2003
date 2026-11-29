#include "bizvault.h"
#include "benchmark/benchmark.h"
#include <iostream>
#include <ctime>
using namespace std;

BizVault::BizVault() : cache(8), graph(16) {
    nextDocId = 1;
}

void BizVault::doAdd(const string& name, const string& content) {
    int dup = fingerprints.insertOrFind(content, nextDocId);
    if (dup != -1) {
        cout << "  Duplicate of doc " << dup << " - not added.\n";
        return;
    }
    int id = nextDocId++;
    index.insert(id, (long)time(0), name);
    cache.put(id, content);
    UndoAction a;
    a.type = "add"; a.docId = id; a.payload = content;
    undo.push(a);
    Job j;
    j.docId = id; j.operation = "index";
    jobs.enqueue(j);
    cout << "  Added doc " << id << " (" << name << ") - " << content.length() << " bytes\n";
}

void BizVault::doUpdate(int id, const string& newContent) {
    AVLNode* n = index.search(id);
    if (!n) { cout << "  Doc " << id << " not found.\n"; return; }
    string oldContent = cache.get(id);
    fingerprints.removeEntry(id);
    int dup = fingerprints.insertOrFind(newContent, id);
    if (dup != -1) {
        fingerprints.removeEntry(id);
        fingerprints.insertOrFind(oldContent, id);
        cout << "  Update would duplicate doc " << dup << " - rejected.\n";
        return;
    }
    cache.put(id, newContent);
    n->date = (long)time(0);
    UndoAction a;
    a.type = "update"; a.docId = id; a.payload = oldContent;
    undo.push(a);
    cout << "  Updated doc " << id << " - new size " << newContent.length() << " bytes\n";
}

void BizVault::doCompress(int id) {
    AVLNode* n = index.search(id);
    if (!n) { cout << "  Doc not found.\n"; return; }
    string content = cache.get(id);
    if (content.empty()) { cout << "  Doc content not in cache.\n"; return; }
    Huffman h;
    string bits = h.compress(content);
    cout << "  Compressed: " << content.length() * 8 << " bits -> " << bits.length() << " bits\n";
    cout << "  Decompress check: " << (h.decompress(bits) == content ? "OK" : "FAIL") << "\n";
}

void BizVault::doList() {
    vector<int> ids = index.inorder();
    if (ids.empty()) { cout << "  Archive empty.\n"; return; }
    cout << "  Indexed docs (AVL inorder, sorted): ";
    for (int i = 0; i < (int)ids.size(); ++i) cout << ids[i] << " ";
    cout << "\n";
}

void BizVault::doSearch(int id) {
    AVLNode* n = index.search(id);
    if (!n) { cout << "  Not found in index.\n"; return; }
    cout << "  Found: id=" << n->key << " name=" << n->name << " date=" << n->date << "\n";
    cout << "  Cache lookup: " << (cache.contains(id) ? "hit" : "miss") << "\n";
}

void BizVault::doRelate(int id) {
    vector<int> related = graph.bfs(id);
    cout << "  BFS related from doc " << id << ": ";
    if (related.empty()) cout << "(none)";
    for (int i = 0; i < (int)related.size(); ++i) cout << related[i] << " ";
    cout << "\n";
}

void BizVault::doAudit(int id) {
    int depth = graph.dfsDepth(id);
    cout << "  DFS max chain depth from doc " << id << ": " << depth << "\n";
}

void BizVault::doRelateAdd(int from, int to) {
    graph.addRef(from, to);
    cout << "  Reference added: " << from << " -> " << to << "\n";
}

void BizVault::doUndo() {
    if (undo.empty()) { cout << "  Nothing to undo.\n"; return; }
    UndoAction a = undo.pop();
    if (a.type == "update") {
        AVLNode* n = index.search(a.docId);
        if (n) {
            fingerprints.removeEntry(a.docId);
            fingerprints.insertOrFind(a.payload, a.docId);
            cache.put(a.docId, a.payload);
            cout << "  Undid: update on doc " << a.docId << " - restored old content\n";
            return;
        }
    }
    cout << "  Undid: " << a.type << " on doc " << a.docId << "\n";
}

void BizVault::doQueue() {
    cout << "  Pending jobs: ";
    int n = 0;
    while (!jobs.empty()) {
        Job j = jobs.dequeue();
        cout << "[" << j.operation << ":" << j.docId << "] ";
        ++n;
        if (n > 20) break;
    }
    if (n == 0) cout << "(none)";
    cout << "\n";
}

void BizVault::doBench() {
    cout << "  Benchmarking sorts on 5000 random ints...\n";
    vector<int> data;
    for (int i = 0; i < 5000; ++i) data.push_back(rand() % 10000);

    vector<int> t;
    clock_t s, e;

    t = data; s = clock(); bubbleSort(t); e = clock();
    cout << "    Bubble:    " << (double)(e - s) / CLOCKS_PER_SEC * 1000 << " ms\n";
    t = data; s = clock(); insertionSort(t); e = clock();
    cout << "    Insertion: " << (double)(e - s) / CLOCKS_PER_SEC * 1000 << " ms\n";
    t = data; s = clock(); mergeSort(t); e = clock();
    cout << "    Merge:     " << (double)(e - s) / CLOCKS_PER_SEC * 1000 << " ms\n";
    t = data; s = clock(); quickSort(t); e = clock();
    cout << "    Quick:     " << (double)(e - s) / CLOCKS_PER_SEC * 1000 << " ms\n";

    cout << "  Search on 100000 sorted ints:\n";
    vector<int> big;
    for (int i = 0; i < 100000; ++i) big.push_back(i);

    s = clock(); int lr = linearSearch(big, 99999); e = clock();
    cout << "    Linear: " << (double)(e - s) / CLOCKS_PER_SEC * 1000 << " ms (idx " << lr << ")\n";
    s = clock(); int br = binarySearch(big, 99999); e = clock();
    cout << "    Binary: " << (double)(e - s) / CLOCKS_PER_SEC * 1000 << " ms (idx " << br << ")\n";

    doStructureBench();   // <-- added call
}

void BizVault::doStructureBench() {
    cout << "\n  Data structure lookup comparison (10,000 lookups):\n";
    AVLTree avl;
    FingerprintTable hash;
    vector<int> linearData;
    for (int i = 0; i < 10000; ++i) {
        avl.insert(i, 0, "doc");
        string content = "content_" + to_string(i);
        hash.insertOrFind(content, i);
        linearData.push_back(i);
    }
    clock_t s = clock();
    for (int i = 0; i < 10000; ++i) avl.search(i);
    clock_t e = clock();
    cout << "    AVL search:     " << (double)(e-s)/CLOCKS_PER_SEC*1000 << " ms\n";

    s = clock();
    for (int i = 0; i < 10000; ++i) {
        string content = "content_" + to_string(i);
        hash.insertOrFind(content, i+99999);
    }
    e = clock();
    cout << "    Hash lookup:    " << (double)(e-s)/CLOCKS_PER_SEC*1000 << " ms\n";

    s = clock();
    for (int i = 0; i < 10000; ++i) linearSearch(linearData, i);
    e = clock();
    cout << "    Linear search:  " << (double)(e-s)/CLOCKS_PER_SEC*1000 << " ms\n";
}