#include "graph.h"

// ==================== FpEntry + FingerprintTable ====================
FpEntry::FpEntry(unsigned long long h, int id) { hash = h; docId = id; next = 0; }

FingerprintTable::FingerprintTable() {
    for (int i = 0; i < NB; ++i) buckets[i] = 0;
    cnt = 0;
}
FingerprintTable::~FingerprintTable() {
    for (int i = 0; i < NB; ++i) {
        FpEntry* c = buckets[i];
        while (c) { FpEntry* n = c->next; delete c; c = n; }
    }
}
unsigned long long FingerprintTable::hash(const string& s) const {
    unsigned long long h = 1469598103934665603ULL;
    for (int i = 0; i < (int)s.length(); ++i) {
        h ^= (unsigned char)s[i];
        h *= 1099511628211ULL;
    }
    return h;
}
int FingerprintTable::insertOrFind(const string& data, int id) {
    unsigned long long hh = hash(data);
    int idx = (int)(hh % NB);
    FpEntry* c = buckets[idx];
    while (c) { if (c->hash == hh && c->docId != id) return c->docId; c = c->next; }
    FpEntry* e = new FpEntry(hh, id);
    e->next = buckets[idx]; buckets[idx] = e; ++cnt;
    return -1;
}
void FingerprintTable::removeEntry(int docId) {
    for (int i = 0; i < NB; ++i) {
        FpEntry* c = buckets[i]; FpEntry* p = 0;
        while (c) {
            if (c->docId == docId) {
                if (p) p->next = c->next; else buckets[i] = c->next;
                delete c; --cnt; return;
            }
            p = c; c = c->next;
        }
    }
}

// ==================== EdgeNode + RefGraph ====================
EdgeNode::EdgeNode(int t) { to = t; next = 0; }

RefGraph::RefGraph(int c) {
    cap = c > 0 ? c : 16;
    numDocs = 0;
    adj = new EdgeNode*[cap];
    for (int i = 0; i < cap; ++i) adj[i] = 0;
}
RefGraph::~RefGraph() {
    for (int i = 0; i < cap; ++i) {
        EdgeNode* c = adj[i];
        while (c) { EdgeNode* n = c->next; delete c; c = n; }
    }
    delete[] adj;
}
void RefGraph::grow() {
    int nc = cap * 2;
    EdgeNode** b = new EdgeNode*[nc];
    for (int i = 0; i < nc; ++i) b[i] = 0;
    for (int i = 0; i < cap; ++i) b[i] = adj[i];
    delete[] adj; adj = b; cap = nc;
}
void RefGraph::addRef(int f, int t) {
    while (f >= cap || t >= cap) grow();
    if (f >= numDocs) numDocs = f + 1;
    if (t >= numDocs) numDocs = t + 1;
    EdgeNode* e = new EdgeNode(t);
    e->next = adj[f]; adj[f] = e;
}
vector<int> RefGraph::bfs(int start) {
    vector<int> result;
    if (start >= numDocs) return result;
    vector<bool> vis;
    for (int i = 0; i < numDocs; ++i) vis.push_back(false);
    vector<int> q;
    q.push_back(start); vis[start] = true;
    int head = 0;
    while (head < (int)q.size()) {
        int cur = q[head++];
        EdgeNode* e = adj[cur];
        while (e) {
            if (!vis[e->to]) {
                vis[e->to] = true;
                q.push_back(e->to);
                if (e->to != start) result.push_back(e->to);
            }
            e = e->next;
        }
    }
    return result;
}
int RefGraph::dfsDepth(int start) {
    if (start >= numDocs) return 0;
    vector<bool> vis;
    for (int i = 0; i < numDocs; ++i) vis.push_back(false);
    return dfsH(start, vis);
}
int RefGraph::dfsH(int n, vector<bool>& vis) {
    vis[n] = true;
    int maxD = 0;
    EdgeNode* e = adj[n];
    while (e) {
        if (!vis[e->to]) {
            int d = dfsH(e->to, vis);
            if (d > maxD) maxD = d;
        }
        e = e->next;
    }
    return 1 + maxD;
}