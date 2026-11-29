#ifndef BIZVAULT_H
#define BIZVAULT_H

#include <string>
#include "linear/linear.h"
#include "hierarchical/hierarchical.h"
#include "graph/graph.h"
using namespace std;

class BizVault {
public:
    AVLTree index;
    LRUCache cache;
    UndoStack undo;
    JobQueue jobs;
    FingerprintTable fingerprints;
    RefGraph graph;
    int nextDocId;

    BizVault();
    void doAdd(const string& name, const string& content);
    void doUpdate(int id, const string& newContent);
    void doCompress(int id);
    void doList();
    void doSearch(int id);
    void doRelate(int id);
    void doAudit(int id);
    void doRelateAdd(int from, int to);
    void doUndo();
    void doQueue();
    void doBench();
    void doStructureBench();
};

#endif