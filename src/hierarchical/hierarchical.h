#ifndef HIERARCHICAL_H
#define HIERARCHICAL_H

#include <string>
#include <vector>
using namespace std;

// ==================== HeapNode + MinHeap ====================
struct HeapNode {
    int freq;
    unsigned char ch;
    bool isLeaf;
    HeapNode* left;
    HeapNode* right;
    int id;
    HeapNode(int f, unsigned char c, bool l, int i);
};

bool heapLess(HeapNode* a, HeapNode* b);

class MinHeap {
public:
    HeapNode** data;
    int cap, cnt;

    MinHeap(int c);
    ~MinHeap();
    void swap(int i, int j);
    void up(int i);
    void down(int i);
    void grow();
    void insert(HeapNode* n);
    HeapNode* extractMin();
    int size() const;
};

// ==================== Huffman ====================
class Huffman {
public:
    HeapNode* root;
    int nextId;

    Huffman();
    ~Huffman();
    void destroy(HeapNode* n);
    void build(const string& input);
    void genCodes(HeapNode* n, string code, string* codes);
    string compress(const string& input);
    string decompress(const string& bits);
};

// ==================== AVLNode + AVLTree ====================
struct AVLNode {
    int key;
    long date;
    string name;
    int height;
    AVLNode* left;
    AVLNode* right;
    AVLNode(int k, long d, const string& n);
};

class AVLTree {
public:
    AVLNode* root;
    int cnt;

    AVLTree();
    ~AVLTree();
    void destroy(AVLNode* n);
    int h(AVLNode* n);
    void updH(AVLNode* n);
    int bf(AVLNode* n);
    AVLNode* rotR(AVLNode* y);
    AVLNode* rotL(AVLNode* x);
    AVLNode* rebal(AVLNode* n);
    AVLNode* insH(AVLNode* n, int k, long d, const string& nm, bool& isNew);
    void insert(int k, long d, const string& nm);
    AVLNode* search(int k);
    void inHelper(AVLNode* n, vector<int>& out);
    vector<int> inorder();
};

#endif