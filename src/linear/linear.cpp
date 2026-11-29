#include "linear.h"

// ==================== ArrayBuffer ====================
ArrayBuffer::ArrayBuffer() { data = 0; count = 0; capacity = 0; }
ArrayBuffer::~ArrayBuffer() { delete[] data; }
void ArrayBuffer::grow(int needed) {
    int newCap = (capacity == 0) ? 64 : capacity * 2;
    while (newCap < needed) newCap *= 2;
    unsigned char* bigger = new unsigned char[newCap];
    for (int i = 0; i < count; ++i) bigger[i] = data[i];
    delete[] data;
    data = bigger;
    capacity = newCap;
}
void ArrayBuffer::append(unsigned char byte) {
    if (count == capacity) grow(count + 1);
    data[count++] = byte;
}
unsigned char ArrayBuffer::at(int i) const { return data[i]; }
int ArrayBuffer::size() const { return count; }
void ArrayBuffer::clear() { count = 0; }
string ArrayBuffer::toString() const {
    string result = "";
    for (int i = 0; i < count; ++i) result += (char)data[i];
    return result;
}

// ==================== DLLNode ====================
DLLNode::DLLNode(int id, const string& d) {
    docId = id; data = d; prev = 0; next = 0;
}

// ==================== DoublyLinkedList ====================
DoublyLinkedList::DoublyLinkedList() { first = 0; last = 0; count = 0; }
DoublyLinkedList::~DoublyLinkedList() {
    DLLNode* c = first;
    while (c) { DLLNode* n = c->next; delete c; c = n; }
}
DLLNode* DoublyLinkedList::pushFront(int id, const string& d) {
    DLLNode* node = new DLLNode(id, d);
    node->next = first;
    if (first) first->prev = node;
    first = node;
    if (!last) last = node;
    ++count;
    return node;
}
void DoublyLinkedList::detach(DLLNode* n) {
    if (!n) return;
    if (n->prev) n->prev->next = n->next; else first = n->next;
    if (n->next) n->next->prev = n->prev; else last = n->prev;
    n->prev = 0; n->next = 0; --count;
}
void DoublyLinkedList::moveToFront(DLLNode* n) {
    if (!n || n == first) return;
    if (n->prev) n->prev->next = n->next; else first = n->next;
    if (n->next) n->next->prev = n->prev; else last = n->prev;
    n->prev = 0; n->next = first;
    if (first) first->prev = n;
    first = n;
}
int DoublyLinkedList::popBack() {
    if (!last) return -1;
    DLLNode* old = last;
    int id = old->docId;
    detach(old); delete old; return id;
}
int DoublyLinkedList::size() const { return count; }

// ==================== LRUCache ====================
LRUCache::LRUCache(int cap) {
    maxCap = cap > 0 ? cap : 1;
    currentSize = hits = misses = 0;
    for (int i = 0; i < 64; ++i) buckets[i] = 0;
}
LRUCache::~LRUCache() {
    for (int i = 0; i < 64; ++i) {
        HashEntry* c = buckets[i];
        while (c) { HashEntry* n = c->next; delete c; c = n; }
    }
}
HashEntry* LRUCache::find(int k) const {
    int idx = k % 64; if (idx < 0) idx += 64;
    HashEntry* c = buckets[idx];
    while (c) { if (c->key == k) return c; c = c->next; }
    return 0;
}
void LRUCache::add(int k, DLLNode* node) {
    int idx = k % 64; if (idx < 0) idx += 64;
    HashEntry* e = new HashEntry;
    e->key = k; e->value = node; e->next = buckets[idx];
    buckets[idx] = e;
}
void LRUCache::removeE(int k) {
    int idx = k % 64; if (idx < 0) idx += 64;
    HashEntry* c = buckets[idx]; HashEntry* p = 0;
    while (c) {
        if (c->key == k) {
            if (p) p->next = c->next; else buckets[idx] = c->next;
            delete c; return;
        }
        p = c; c = c->next;
    }
}
void LRUCache::put(int id, const string& d) {
    HashEntry* ex = find(id);
    if (ex) { ex->value->data = d; list.moveToFront(ex->value); return; }
    if (currentSize >= maxCap) {
        DLLNode* old = list.last;
        if (old) { int oid = old->docId; list.popBack(); removeE(oid); --currentSize; }
    }
    DLLNode* node = list.pushFront(id, d);
    add(id, node); ++currentSize;
}
string LRUCache::get(int id) {
    HashEntry* e = find(id);
    if (!e) { ++misses; return ""; }
    ++hits; list.moveToFront(e->value);
    return e->value->data;
}
bool LRUCache::contains(int id) { return find(id) != 0; }

// ==================== UndoStack ====================
UndoAction::UndoAction() { docId = -1; }
UndoStack::UndoStack() { cap = 8; cnt = 0; items = new UndoAction[cap]; }
UndoStack::~UndoStack() { delete[] items; }
void UndoStack::push(const UndoAction& a) {
    if (cnt == cap) {
        cap *= 2;
        UndoAction* b = new UndoAction[cap];
        for (int i = 0; i < cnt; ++i) b[i] = items[i];
        delete[] items; items = b;
    }
    items[cnt++] = a;
}
UndoAction UndoStack::pop() {
    if (cnt == 0) { UndoAction e; return e; }
    return items[--cnt];
}
bool UndoStack::empty() const { return cnt == 0; }

// ==================== JobQueue ====================
Job::Job() { docId = -1; }
JobQueue::JobQueue() { cap = 8; front = 0; cnt = 0; items = new Job[cap]; }
JobQueue::~JobQueue() { delete[] items; }
void JobQueue::enqueue(const Job& j) {
    if (cnt == cap) {
        int nc = cap * 2;
        Job* b = new Job[nc];
        for (int i = 0; i < cnt; ++i) b[i] = items[(front + i) % cap];
        delete[] items; items = b; cap = nc; front = 0;
    }
    items[(front + cnt) % cap] = j; ++cnt;
}
Job JobQueue::dequeue() {
    if (cnt == 0) { Job e; return e; }
    Job r = items[front];
    front = (front + 1) % cap; --cnt; return r;
}
bool JobQueue::empty() const { return cnt == 0; }