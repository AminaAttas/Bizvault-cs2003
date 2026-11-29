#include <iostream>
#include <string>
using namespace std;

// ==================== DLLNode ====================
struct DLLNode {
    int docId;
    string data;
    DLLNode* prev;
    DLLNode* next;
    DLLNode(int id, const string& d) {
        docId = id;
        data = d;
        prev = 0;
        next = 0;
    }
};

// ==================== DoublyLinkedList ====================
class DoublyLinkedList {
public:
    DLLNode* first;
    DLLNode* last;
    int count;

    DoublyLinkedList() { first = 0; last = 0; count = 0; }
    ~DoublyLinkedList() {
        DLLNode* cur = first;
        while (cur != 0) {
            DLLNode* n = cur->next;
            delete cur;
            cur = n;
        }
    }
    DLLNode* pushFront(int id, const string& data) {
        DLLNode* node = new DLLNode(id, data);
        node->next = first;
        if (first != 0) first->prev = node;
        first = node;
        if (last == 0) last = node;
        ++count;
        return node;
    }
    void detach(DLLNode* node) {
        if (node == 0) return;
        if (node->prev != 0) node->prev->next = node->next;
        else first = node->next;
        if (node->next != 0) node->next->prev = node->prev;
        else last = node->prev;
        node->prev = 0;
        node->next = 0;
        --count;
    }
    void moveToFront(DLLNode* node) {
        if (node == 0 || node == first) return;
        if (node->prev != 0) node->prev->next = node->next;
        else first = node->next;
        if (node->next != 0) node->next->prev = node->prev;
        else last = node->prev;
        node->prev = 0;
        node->next = first;
        if (first != 0) first->prev = node;
        first = node;
        if (last == 0) last = node;
    }
    int popBack() {
        if (last == 0) return -1;
        DLLNode* old = last;
        int id = old->docId;
        detach(old);
        delete old;
        return id;
    }
    int size() const { return count; }
    bool empty() const { return count == 0; }
};

// ==================== UndoAction ====================
struct UndoAction {
    string type;
    int docId;
    string payload;
    UndoAction() { docId = -1; }
};

// ==================== UndoStack ====================
class UndoStack {
public:
    UndoAction* items;
    int count;
    int capacity;

    UndoStack() {
        capacity = 8;
        count = 0;
        items = new UndoAction[capacity];
    }
    ~UndoStack() { delete[] items; }
    void grow() {
        capacity *= 2;
        UndoAction* bigger = new UndoAction[capacity];
        for (int i = 0; i < count; ++i) bigger[i] = items[i];
        delete[] items;
        items = bigger;
    }
    void push(const UndoAction& a) {
        if (count == capacity) grow();
        items[count] = a;
        ++count;
    }
    UndoAction pop() {
        if (count == 0) { UndoAction e; return e; }
        --count;
        return items[count];
    }
    UndoAction top() const {
        if (count == 0) { UndoAction e; return e; }
        return items[count - 1];
    }
    bool empty() const { return count == 0; }
    int size() const { return count; }
};

// ==================== Job ====================
struct Job {
    int docId;
    string operation;
    Job() { docId = -1; }
};

// ==================== JobQueue ====================
class JobQueue {
public:
    Job* items;
    int capacity;
    int front;
    int count;

    JobQueue() {
        capacity = 8;
        front = 0;
        count = 0;
        items = new Job[capacity];
    }
    ~JobQueue() { delete[] items; }
    void grow() {
        int newCap = capacity * 2;
        Job* bigger = new Job[newCap];
        for (int i = 0; i < count; ++i) bigger[i] = items[(front + i) % capacity];
        delete[] items;
        items = bigger;
        capacity = newCap;
        front = 0;
    }
    void enqueue(const Job& j) {
        if (count == capacity) grow();
        items[(front + count) % capacity] = j;
        ++count;
    }
    Job dequeue() {
        if (count == 0) { Job e; return e; }
        Job result = items[front];
        front = (front + 1) % capacity;
        --count;
        return result;
    }
    bool empty() const { return count == 0; }
    int size() const { return count; }
};

// ==================== ArrayBuffer ====================
class ArrayBuffer {
public:
    unsigned char* data;
    int count;
    int capacity;

    ArrayBuffer() { data = 0; count = 0; capacity = 0; }
    ~ArrayBuffer() { delete[] data; }
    void grow(int needed) {
        int newCap = (capacity == 0) ? 64 : capacity * 2;
        while (newCap < needed) newCap *= 2;
        unsigned char* bigger = new unsigned char[newCap];
        for (int i = 0; i < count; ++i) bigger[i] = data[i];
        delete[] data;
        data = bigger;
        capacity = newCap;
    }
    void append(unsigned char byte) {
        if (count == capacity) grow(count + 1);
        data[count++] = byte;
    }
    unsigned char at(int i) const { return data[i]; }
    int size() const { return count; }
    void clear() { count = 0; }
};

// ==================== HashEntry ====================
struct HashEntry {
    int key;
    DLLNode* value;
    HashEntry* next;
};

// ==================== LRUCache ====================
class LRUCache {
public:
    int maxCapacity;
    DoublyLinkedList list;
    HashEntry* buckets[64];
    int currentSize;
    int hitCount;
    int missCount;

    LRUCache(int cap) {
        maxCapacity = (cap > 0) ? cap : 1;
        currentSize = 0;
        hitCount = 0;
        missCount = 0;
        for (int i = 0; i < 64; ++i) buckets[i] = 0;
    }
    ~LRUCache() {
        for (int i = 0; i < 64; ++i) {
            HashEntry* cur = buckets[i];
            while (cur != 0) {
                HashEntry* n = cur->next;
                delete cur;
                cur = n;
            }
        }
    }
    int bucketIndex(int key) const {
        int idx = key % 64;
        if (idx < 0) idx += 64;
        return idx;
    }
    HashEntry* findEntry(int key) const {
        int idx = bucketIndex(key);
        HashEntry* cur = buckets[idx];
        while (cur != 0) {
            if (cur->key == key) return cur;
            cur = cur->next;
        }
        return 0;
    }
    void addEntry(int key, DLLNode* node) {
        int idx = bucketIndex(key);
        HashEntry* e = new HashEntry;
        e->key = key;
        e->value = node;
        e->next = buckets[idx];
        buckets[idx] = e;
    }
    void removeEntry(int key) {
        int idx = bucketIndex(key);
        HashEntry* cur = buckets[idx];
        HashEntry* prev = 0;
        while (cur != 0) {
            if (cur->key == key) {
                if (prev == 0) buckets[idx] = cur->next;
                else prev->next = cur->next;
                delete cur;
                return;
            }
            prev = cur;
            cur = cur->next;
        }
    }
    void put(int docId, const string& data) {
        HashEntry* existing = findEntry(docId);
        if (existing != 0) {
            existing->value->data = data;
            list.moveToFront(existing->value);
            return;
        }
        if (currentSize >= maxCapacity) {
            DLLNode* old = list.last;
            if (old != 0) {
                int oldId = old->docId;
                list.popBack();
                removeEntry(oldId);
                --currentSize;
            }
        }
        DLLNode* node = list.pushFront(docId, data);
        addEntry(docId, node);
        ++currentSize;
    }
    string get(int docId) {
        HashEntry* e = findEntry(docId);
        if (e == 0) {
            ++missCount;
            return "";
        }
        ++hitCount;
        list.moveToFront(e->value);
        return e->value->data;
    }
    bool contains(int docId) { return findEntry(docId) != 0; }
    int hits() const { return hitCount; }
    int misses() const { return missCount; }
    int size() const { return currentSize; }
    int capacity() const { return maxCapacity; }
};

// ==================== TESTS ====================
int passed = 0;
int failed = 0;

void check(bool condition, const char* msg) {
    if (condition) {
        ++passed;
    } else {
        ++failed;
        cout << "FAIL: " << msg << "\n";
    }
}

void testDLL() {
    DoublyLinkedList list;
    check(list.empty(), "DLL empty");
    DLLNode* a = list.pushFront(1, "A");
    DLLNode* b = list.pushFront(2, "B");
    DLLNode* c = list.pushFront(3, "C");
    check(list.size() == 3, "DLL size 3");
    check(list.first == c, "DLL head C");
    check(list.last == a, "DLL tail A");
    list.moveToFront(a);
    check(list.first == a, "moveToFront A");
    check(list.size() == 3, "size still 3");
    list.detach(b);
    check(list.size() == 2, "detach 2");
    delete b;
    check(list.popBack() == c->docId, "popBack C");
    cout << "DLL done\n";
}

void testLRU() {
    LRUCache cache(2);
    cache.put(1, "one");
    cache.put(2, "two");
    check(cache.get(1) == "one", "hit 1");
    cache.put(3, "three");
    check(cache.get(2) == "", "evicted 2");
    check(cache.get(1) == "one", "1 still there");
    check(cache.get(3) == "three", "3 there");
    check(cache.contains(1), "contains 1");
    check(!cache.contains(99), "no 99");
    check(cache.size() == 2, "size 2");
    cout << "LRU done\n";
}

void testStack() {
    UndoStack s;
    check(s.empty(), "stack empty");
    UndoAction a;
    a.type = "add";
    a.docId = 1;
    UndoAction b;
    b.type = "delete";
    b.docId = 2;
    s.push(a);
    s.push(b);
    check(s.size() == 2, "stack 2");
    check(s.pop().docId == 2, "LIFO 2");
    check(s.top().docId == 1, "top 1");
    s.pop();
    check(s.empty(), "empty after");
    check(s.pop().docId == -1, "sentinel");
    cout << "Stack done\n";
}

void testQueue() {
    JobQueue q;
    check(q.empty(), "queue empty");
    Job j1;
    j1.docId = 1;
    j1.operation = "compress";
    Job j2;
    j2.docId = 2;
    j2.operation = "decompress";
    q.enqueue(j1);
    q.enqueue(j2);
    check(q.size() == 2, "queue 2");
    check(q.dequeue().docId == 1, "FIFO 1");
    check(q.dequeue().docId == 2, "FIFO 2");
    check(q.empty(), "empty after");
    check(q.dequeue().docId == -1, "sentinel");
    cout << "Queue done\n";
}

void testBuffer() {
    ArrayBuffer buf;
    check(buf.size() == 0, "buffer empty");
    for (int i = 0; i < 100; ++i) buf.append((unsigned char)i);
    check(buf.size() == 100, "buffer 100");
    check(buf.at(0) == 0, "at 0");
    check(buf.at(99) == 99, "at 99");
    buf.clear();
    check(buf.size() == 0, "cleared");
    cout << "Buffer done\n";
}

int main() {
    cout << "=== Member A tests ===\n";
    testDLL();
    testLRU();
    testStack();
    testQueue();
    testBuffer();
    cout << "\nPassed: " << passed << ", Failed: " << failed << "\n";
    return 0;
}