#include "hierarchical.h"

// ==================== HeapNode + heapLess ====================
HeapNode::HeapNode(int f, unsigned char c, bool l, int i) {
    freq = f; ch = c; isLeaf = l; left = 0; right = 0; id = i;
}
bool heapLess(HeapNode* a, HeapNode* b) {
    if (a->freq != b->freq) return a->freq < b->freq;
    return a->id < b->id;
}

// ==================== MinHeap ====================
MinHeap::MinHeap(int c) { cap = c > 0 ? c : 8; cnt = 0; data = new HeapNode*[cap]; }
MinHeap::~MinHeap() { delete[] data; }
void MinHeap::swap(int i, int j) { HeapNode* t = data[i]; data[i] = data[j]; data[j] = t; }
void MinHeap::up(int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (heapLess(data[i], data[p])) { swap(i, p); i = p; } else break;
    }
}
void MinHeap::down(int i) {
    while (true) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < cnt && heapLess(data[l], data[s])) s = l;
        if (r < cnt && heapLess(data[r], data[s])) s = r;
        if (s == i) break;
        swap(i, s); i = s;
    }
}
void MinHeap::grow() {
    int nc = cap * 2;
    HeapNode** b = new HeapNode*[nc];
    for (int i = 0; i < cnt; ++i) b[i] = data[i];
    delete[] data; data = b; cap = nc;
}
void MinHeap::insert(HeapNode* n) {
    if (cnt == cap) grow();
    data[cnt] = n; up(cnt); ++cnt;
}
HeapNode* MinHeap::extractMin() {
    if (cnt == 0) return 0;
    HeapNode* m = data[0];
    data[0] = data[cnt - 1]; --cnt;
    if (cnt > 0) down(0);
    return m;
}
int MinHeap::size() const { return cnt; }

// ==================== Huffman ====================
Huffman::Huffman() { root = 0; nextId = 0; }
Huffman::~Huffman() { destroy(root); }
void Huffman::destroy(HeapNode* n) {
    if (!n) return;
    destroy(n->left); destroy(n->right); delete n;
}
void Huffman::build(const string& input) {
    destroy(root); root = 0; nextId = 0;
    if (input.empty()) return;
    int freq[256];
    for (int i = 0; i < 256; ++i) freq[i] = 0;
    for (int i = 0; i < (int)input.length(); ++i) freq[(unsigned char)input[i]]++;
    MinHeap heap(16);
    for (int i = 0; i < 256; ++i)
        if (freq[i] > 0) heap.insert(new HeapNode(freq[i], (unsigned char)i, true, nextId++));
    if (heap.size() == 1) { root = heap.extractMin(); return; }
    while (heap.size() > 1) {
        HeapNode* a = heap.extractMin();
        HeapNode* b = heap.extractMin();
        HeapNode* p = new HeapNode(a->freq + b->freq, 0, false, nextId++);
        p->left = a; p->right = b;
        heap.insert(p);
    }
    root = heap.extractMin();
}
void Huffman::genCodes(HeapNode* n, string code, string* codes) {
    if (!n) return;
    if (n->isLeaf) { if (code.empty()) code = "0"; codes[(unsigned char)n->ch] = code; return; }
    genCodes(n->left, code + "0", codes);
    genCodes(n->right, code + "1", codes);
}
string Huffman::compress(const string& input) {
    build(input);
    if (input.empty()) return "";
    string codes[256];
    genCodes(root, "", codes);
    string bits = "";
    for (int i = 0; i < (int)input.length(); ++i) bits += codes[(unsigned char)input[i]];
    return bits;
}
string Huffman::decompress(const string& bits) {
    if (!root) return "";
    string r = "";
    if (root->isLeaf) {
        for (int i = 0; i < (int)bits.length(); ++i) r += (char)root->ch;
        return r;
    }
    HeapNode* cur = root;
    for (int i = 0; i < (int)bits.length(); ++i) {
        cur = (bits[i] == '0') ? cur->left : cur->right;
        if (!cur) return "";
        if (cur->isLeaf) { r += (char)cur->ch; cur = root; }
    }
    return r;
}

// ==================== AVLNode + AVLTree ====================
AVLNode::AVLNode(int k, long d, const string& n) {
    key = k; date = d; name = n; height = 1; left = 0; right = 0;
}
AVLTree::AVLTree() { root = 0; cnt = 0; }
AVLTree::~AVLTree() { destroy(root); }
void AVLTree::destroy(AVLNode* n) {
    if (!n) return;
    destroy(n->left); destroy(n->right); delete n;
}
int AVLTree::h(AVLNode* n) { return n ? n->height : 0; }
void AVLTree::updH(AVLNode* n) {
    if (!n) return;
    int l = h(n->left), r = h(n->right);
    n->height = 1 + (l > r ? l : r);
}
int AVLTree::bf(AVLNode* n) { return n ? h(n->left) - h(n->right) : 0; }
AVLNode* AVLTree::rotR(AVLNode* y) {
    AVLNode* x = y->left; AVLNode* T2 = x->right;
    x->right = y; y->left = T2;
    updH(y); updH(x); return x;
}
AVLNode* AVLTree::rotL(AVLNode* x) {
    AVLNode* y = x->right; AVLNode* T2 = y->left;
    y->left = x; x->right = T2;
    updH(x); updH(y); return y;
}
AVLNode* AVLTree::rebal(AVLNode* n) {
    updH(n);
    int b = bf(n);
    if (b > 1) { if (bf(n->left) < 0) n->left = rotL(n->left); return rotR(n); }
    if (b < -1) { if (bf(n->right) > 0) n->right = rotR(n->right); return rotL(n); }
    return n;
}
AVLNode* AVLTree::insH(AVLNode* n, int k, long d, const string& nm, bool& isNew) {
    if (!n) { isNew = true; return new AVLNode(k, d, nm); }
    if (k < n->key) n->left = insH(n->left, k, d, nm, isNew);
    else if (k > n->key) n->right = insH(n->right, k, d, nm, isNew);
    else { isNew = false; n->date = d; n->name = nm; return n; }
    return rebal(n);
}
void AVLTree::insert(int k, long d, const string& nm) {
    bool isNew = false;
    root = insH(root, k, d, nm, isNew);
    if (isNew) ++cnt;
}
AVLNode* AVLTree::search(int k) {
    AVLNode* cur = root;
    while (cur) {
        if (k == cur->key) return cur;
        cur = (k < cur->key) ? cur->left : cur->right;
    }
    return 0;
}
void AVLTree::inHelper(AVLNode* n, vector<int>& out) {
    if (!n) return;
    inHelper(n->left, out);
    out.push_back(n->key);
    inHelper(n->right, out);
}
vector<int> AVLTree::inorder() {
    vector<int> v;
    inHelper(root, v);
    return v;
}