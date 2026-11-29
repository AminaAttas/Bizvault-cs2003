#ifndef LINEAR_H
#define LINEAR_H
#include <string>
using namespace std;

// ==================== ArrayBuffer ====================
class ArrayBuffer {
public:
    unsigned char* data;
    int count;
    int capacity;

    ArrayBuffer();
    ~ArrayBuffer();
    void grow(int needed);
    void append(unsigned char byte);
    unsigned char at(int i) const;
    int size() const;
    void clear();
    string toString() const;
};

// ==================== DLLNode ====================
struct DLLNode {
    int docId;
    string data;
    DLLNode* prev;
    DLLNode* next;
    DLLNode(int id, const string& d);
};

// ==================== DoublyLinkedList ====================
class DoublyLinkedList {
public:
    DLLNode* first;
    DLLNode* last;
    int count;

    DoublyLinkedList();
    ~DoublyLinkedList();
    DLLNode* pushFront(int id, const string& d);
    void detach(DLLNode* n);
    void moveToFront(DLLNode* n);
    int popBack();
    int size() const;
};

// ==================== LRUCache ====================
struct HashEntry {
    int key;
    DLLNode* value;
    HashEntry* next;
};

class LRUCache {
public:
    int maxCap;
    DoublyLinkedList list;
    HashEntry* buckets[64];
    int currentSize, hits, misses;

    LRUCache(int cap);
    ~LRUCache();
    HashEntry* find(int k) const;
    void add(int k, DLLNode* node);
    void removeE(int k);
    void put(int id, const string& d);
    string get(int id);
    bool contains(int id);
};

// ==================== UndoStack ====================
struct UndoAction {
    string type;
    int docId;
    string payload;
    UndoAction();
};

class UndoStack {
public:
    UndoAction* items;
    int cap, cnt;

    UndoStack();
    ~UndoStack();
    void push(const UndoAction& a);
    UndoAction pop();
    bool empty() const;
};

// ==================== JobQueue ====================
struct Job {
    int docId;
    string operation;
    Job();
};

class JobQueue {
public:
    Job* items;
    int cap, front, cnt;

    JobQueue();
    ~JobQueue();
    void enqueue(const Job& j);
    Job dequeue();
    bool empty() const;
};

#endif