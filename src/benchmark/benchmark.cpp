#include "benchmark.h"

void bubbleSort(vector<int>& a) {
    int n = (int)a.size();
    for (int i = 0; i < n - 1; ++i) {
        bool sw = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            if (a[j] > a[j + 1]) { int t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; sw = true; }
        }
        if (!sw) break;
    }
}
void insertionSort(vector<int>& a) {
    int n = (int)a.size();
    for (int i = 1; i < n; ++i) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
}
static void mergeH(vector<int>& a, int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    vector<int> L, R;
    for (int i = 0; i < n1; ++i) L.push_back(a[l + i]);
    for (int i = 0; i < n2; ++i) R.push_back(a[m + 1 + i]);
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) a[k++] = L[i++]; else a[k++] = R[j++];
    }
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
}
static void mergeH2(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeH2(a, l, m);
    mergeH2(a, m + 1, r);
    mergeH(a, l, m, r);
}
void mergeSort(vector<int>& a) {
    if (a.size() < 2) return;
    mergeH2(a, 0, (int)a.size() - 1);
}
static int partition(vector<int>& a, int low, int high) {
    int pivot = a[high], i = low - 1;
    for (int j = low; j < high; ++j) {
        if (a[j] < pivot) { ++i; int t = a[i]; a[i] = a[j]; a[j] = t; }
    }
    int t = a[i + 1]; a[i + 1] = a[high]; a[high] = t;
    return i + 1;
}
static void qsH(vector<int>& a, int low, int high) {
    if (low >= high) return;
    int p = partition(a, low, high);
    qsH(a, low, p - 1);
    qsH(a, p + 1, high);
}
void quickSort(vector<int>& a) {
    if (a.size() < 2) return;
    qsH(a, 0, (int)a.size() - 1);
}
int linearSearch(const vector<int>& a, int t) {
    for (int i = 0; i < (int)a.size(); ++i) if (a[i] == t) return i;
    return -1;
}
static int bSearchH(const vector<int>& a, int t, int lo, int hi) {
    if (lo > hi) return -1;
    int m = lo + (hi - lo) / 2;
    if (a[m] == t) return m;
    if (a[m] > t) return bSearchH(a, t, lo, m - 1);
    return bSearchH(a, t, m + 1, hi);
}
int binarySearch(const vector<int>& a, int t) {
    if (a.empty()) return -1;
    return bSearchH(a, t, 0, (int)a.size() - 1);
}