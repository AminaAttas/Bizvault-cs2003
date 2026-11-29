#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ==================== MinHeap ====================

struct HeapNode {
    int freq;
    unsigned char ch;
    bool isLeaf;
    HeapNode* left;
    HeapNode* right;
    int id;

    HeapNode(int f, unsigned char c, bool leaf, int i) {
        freq = f;
        ch = c;
        isLeaf = leaf;
        left = 0;
        right = 0;
        id = i;
    }
};

bool heapLess(HeapNode* a, HeapNode* b) {
    if (a->freq != b->freq) return a->freq < b->freq;
    return a->id < b->id;
}

class MinHeap {
public:
    HeapNode** data;
    int capacity;
    int count;

    MinHeap(int cap) {
        capacity = cap > 0 ? cap : 8;
        count = 0;
        data = new HeapNode*[capacity];
    }
    ~MinHeap() { delete[] data; }

    void swapNodes(int i, int j) {
        HeapNode* t = data[i];
        data[i] = data[j];
        data[j] = t;
    }
    void bubbleUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (heapLess(data[i], data[p])) {
                swapNodes(i, p);
                i = p;
            } else break;
        }
    }
    void bubbleDown(int i) {
        while (true) {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int smallest = i;
            if (l < count && heapLess(data[l], data[smallest])) smallest = l;
            if (r < count && heapLess(data[r], data[smallest])) smallest = r;
            if (smallest == i) break;
            swapNodes(i, smallest);
            i = smallest;
        }
    }
    void grow() {
        int newCap = capacity * 2;
        HeapNode** bigger = new HeapNode*[newCap];
        for (int i = 0; i < count; ++i) bigger[i] = data[i];
        delete[] data;
        data = bigger;
        capacity = newCap;
    }
    void insert(HeapNode* n) {
        if (count == capacity) grow();
        data[count] = n;
        bubbleUp(count);
        ++count;
    }
    HeapNode* extractMin() {
        if (count == 0) return 0;
        HeapNode* minNode = data[0];
        data[0] = data[count - 1];
        --count;
        if (count > 0) bubbleDown(0);
        return minNode;
    }
    int size() const { return count; }
    bool empty() const { return count == 0; }
};

// ==================== Huffman ====================

class Huffman {
public:
    HeapNode* root;
    int nextId;

    Huffman() {
        root = 0;
        nextId = 0;
    }
    ~Huffman() { destroyTree(root); }

    void destroyTree(HeapNode* n) {
        if (n == 0) return;
        destroyTree(n->left);
        destroyTree(n->right);
        delete n;
    }

    void buildTree(const string& input) {
        destroyTree(root);
        root = 0;
        nextId = 0;

        if (input.length() == 0) return;

        int freq[256];
        for (int i = 0; i < 256; ++i) freq[i] = 0;
        for (int i = 0; i < (int)input.length(); ++i) {
            freq[(unsigned char)input[i]]++;
        }

        MinHeap heap(16);
        for (int i = 0; i < 256; ++i) {
            if (freq[i] > 0) {
                HeapNode* leaf = new HeapNode(freq[i], (unsigned char)i, true, nextId++);
                heap.insert(leaf);
            }
        }

        if (heap.size() == 1) {
            root = heap.extractMin();
            return;
        }

        while (heap.size() > 1) {
            HeapNode* a = heap.extractMin();
            HeapNode* b = heap.extractMin();
            HeapNode* parent = new HeapNode(a->freq + b->freq, 0, false, nextId++);
            parent->left = a;
            parent->right = b;
            heap.insert(parent);
        }
        root = heap.extractMin();
    }

    void generateCodes(HeapNode* n, string code, string* codes) {
        if (n == 0) return;
        if (n->isLeaf) {
            if (code.empty()) code = "0";
            codes[(unsigned char)n->ch] = code;
            return;
        }
        generateCodes(n->left, code + "0", codes);
        generateCodes(n->right, code + "1", codes);
    }

    string compress(const string& input) {
        buildTree(input);
        if (input.length() == 0) return "";

        string codes[256];
        generateCodes(root, "", codes);

        string bits = "";
        for (int i = 0; i < (int)input.length(); ++i) {
            bits += codes[(unsigned char)input[i]];
        }
        return bits;
    }

    string decompress(const string& bits) {
        if (root == 0) return "";
        string result = "";

        if (root->isLeaf) {
            for (int i = 0; i < (int)bits.length(); ++i) {
                result += (char)root->ch;
            }
            return result;
        }

        HeapNode* cur = root;
        for (int i = 0; i < (int)bits.length(); ++i) {
            if (bits[i] == '0') cur = cur->left;
            else cur = cur->right;
            if (cur == 0) return "";
            if (cur->isLeaf) {
                result += (char)cur->ch;
                cur = root;
            }
        }
        return result;
    }

    int distinctChars() {
        if (root == 0) return 0;
        int c = 0;
        countLeaves(root, c);
        return c;
    }
    void countLeaves(HeapNode* n, int& c) {
        if (n == 0) return;
        if (n->isLeaf) { ++c; return; }
        countLeaves(n->left, c);
        countLeaves(n->right, c);
    }
};

// ==================== AVLTree ====================

struct AVLNode {
    int key;
    long date;
    string name;
    int height;
    AVLNode* left;
    AVLNode* right;
    AVLNode(int k, long d, const string& n) {
        key = k;
        date = d;
        name = n;
        height = 1;
        left = 0;
        right = 0;
    }
};

class AVLTree {
public:
    AVLNode* root;
    int count;

    AVLTree() { root = 0; count = 0; }
    ~AVLTree() { destroy(root); }

    void destroy(AVLNode* n) {
        if (n == 0) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    int getHeight(AVLNode* n) { return n == 0 ? 0 : n->height; }

    void updateHeight(AVLNode* n) {
        if (n == 0) return;
        int lh = getHeight(n->left);
        int rh = getHeight(n->right);
        n->height = 1 + (lh > rh ? lh : rh);
    }

    int balanceFactor(AVLNode* n) {
        if (n == 0) return 0;
        return getHeight(n->left) - getHeight(n->right);
    }

    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    AVLNode* rebalance(AVLNode* node) {
        updateHeight(node);
        int bf = balanceFactor(node);

        if (bf > 1) {
            if (balanceFactor(node->left) < 0)
                node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (bf < -1) {
            if (balanceFactor(node->right) > 0)
                node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    AVLNode* insertHelper(AVLNode* node, int key, long date, const string& name, bool& isNew) {
        if (node == 0) {
            isNew = true;
            return new AVLNode(key, date, name);
        }
        if (key < node->key)
            node->left = insertHelper(node->left, key, date, name, isNew);
        else if (key > node->key)
            node->right = insertHelper(node->right, key, date, name, isNew);
        else {
            isNew = false;
            node->date = date;
            node->name = name;
            return node;
        }
        return rebalance(node);
    }

    void insert(int key, long date, const string& name) {
        bool isNew = false;
        root = insertHelper(root, key, date, name, isNew);
        if (isNew) ++count;
    }

    AVLNode* searchHelper(AVLNode* node, int key) {
        if (node == 0) return 0;
        if (key == node->key) return node;
        if (key < node->key) return searchHelper(node->left, key);
        return searchHelper(node->right, key);
    }

    AVLNode* search(int key) { return searchHelper(root, key); }
    bool contains(int key) { return searchHelper(root, key) != 0; }
    int size() const { return count; }
    int treeHeight() { return getHeight(root); }

    void inorderHelper(AVLNode* n, vector<int>& out) {
        if (n == 0) return;
        inorderHelper(n->left, out);
        out.push_back(n->key);
        inorderHelper(n->right, out);
    }
    vector<int> inorder() {
        vector<int> out;
        inorderHelper(root, out);
        return out;
    }
};

// ==================== TESTS ====================

int passed = 0;
int failed = 0;

void check(bool cond, const char* msg) {
    if (cond) ++passed;
    else { ++failed; cout << "FAIL: " << msg << "\n"; }
}

void testHeap() {
    MinHeap heap(8);
    check(heap.empty(), "heap empty");
    heap.insert(new HeapNode(5, 'a', true, 1));
    heap.insert(new HeapNode(1, 'b', true, 2));
    heap.insert(new HeapNode(3, 'c', true, 3));
    heap.insert(new HeapNode(2, 'd', true, 4));
    check(heap.size() == 4, "heap size 4");

    HeapNode* n;
    n = heap.extractMin(); check(n->freq == 1, "min 1"); delete n;
    n = heap.extractMin(); check(n->freq == 2, "min 2"); delete n;
    n = heap.extractMin(); check(n->freq == 3, "min 3"); delete n;
    n = heap.extractMin(); check(n->freq == 5, "min 5"); delete n;
    check(heap.empty(), "heap empty after drain");

    cout << "Heap done\n";
}

void testHuffman() {
    Huffman h;

    string s1 = "hello";
    string bits1 = h.compress(s1);
    check(h.decompress(bits1) == s1, "huffman roundtrip hello");

    string s2 = "the quick brown fox jumps over the lazy dog";
    string bits2 = h.compress(s2);
    check(h.decompress(bits2) == s2, "huffman roundtrip pangram");

    string s3 = "aaaaaaaaaaaaaaa";
    string bits3 = h.compress(s3);
    check(h.decompress(bits3) == s3, "huffman roundtrip repeats");

    string s4 = "";
    string bits4 = h.compress(s4);
    check(h.decompress(bits4) == s4, "huffman roundtrip empty");

    string s5 = "x";
    string bits5 = h.compress(s5);
    check(h.decompress(bits5) == s5, "huffman roundtrip single char");

    string s6 = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
    string bits6 = h.compress(s6);
    check((int)bits6.length() < (int)s6.length() * 8, "huffman compresses repeats");

    cout << "Huffman done\n";
}

void testAVL() {
    AVLTree tree;
    check(tree.size() == 0, "avl empty");

    for (int i = 1; i <= 15; ++i) {
        tree.insert(i, i * 100, "doc");
    }
    check(tree.size() == 15, "avl size 15");
    check(tree.contains(7), "avl contains 7");
    check(tree.contains(1), "avl contains 1");
    check(tree.contains(15), "avl contains 15");
    check(!tree.contains(99), "avl not contains 99");
    check(tree.treeHeight() <= 6, "avl balanced height");

    vector<int> order = tree.inorder();
    bool sorted = true;
    for (int i = 1; i < (int)order.size(); ++i) {
        if (order[i] <= order[i - 1]) sorted = false;
    }
    check(sorted, "avl inorder sorted");
    check((int)order.size() == 15, "avl inorder size");

    AVLTree t2;
    t2.insert(30, 0, "");
    t2.insert(10, 0, "");
    t2.insert(20, 0, "");
    check(t2.contains(20), "avl LR rotation root");
    check(t2.contains(10), "avl LR rotation left");
    check(t2.contains(30), "avl LR rotation right");
    check(t2.size() == 3, "avl LR size 3");
    check(t2.treeHeight() == 2, "avl LR balanced height");

    AVLTree t3;
    t3.insert(10, 0, "");
    t3.insert(30, 0, "");
    t3.insert(20, 0, "");
    check(t3.contains(20), "avl RL rotation");
    check(t3.treeHeight() == 2, "avl RL balanced height");

    AVLTree t4;
    t4.insert(5, 100, "first");
    t4.insert(5, 200, "second");
    check(t4.size() == 1, "avl update no dup");
    check(t4.search(5)->date == 200, "avl update date");
    check(t4.search(5)->name == "second", "avl update name");

    cout << "AVL done\n";
}

int main() {
    cout << "=== Member B tests ===\n";
    testHeap();
    testHuffman();
    testAVL();
    cout << "\nPassed: " << passed << ", Failed: " << failed << "\n";
    return (failed == 0) ? 0 : 1;
}