#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
using namespace std;

// ==================== Sorts ====================

// Bubble sort: O(n^2) worst, Omega(n) best (already sorted)
void bubbleSort(vector<int>& a) {
    int n = (int)a.size();
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
                swapped = true;
            }
        }
        if (!swapped) break;   // Omega(n) best case
    }
}

// Insertion sort: O(n^2) worst, Omega(n) best
void insertionSort(vector<int>& a) {
    int n = (int)a.size();
    for (int i = 1; i < n; ++i) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
    }
}

// Merge sort: Theta(n log n) always
void mergeHelper(vector<int>& a, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<int> L, R;
    for (int i = 0; i < n1; ++i) L.push_back(a[left + i]);
    for (int i = 0; i < n2; ++i) R.push_back(a[mid + 1 + i]);

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) a[k++] = L[i++];
        else a[k++] = R[j++];
    }
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
}

void mergeSortHelper(vector<int>& a, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortHelper(a, left, mid);
    mergeSortHelper(a, mid + 1, right);
    mergeHelper(a, left, mid, right);
}

void mergeSort(vector<int>& a) {
    if (a.size() < 2) return;
    mergeSortHelper(a, 0, (int)a.size() - 1);
}

// Quick sort: average O(n log n), worst O(n^2)
int partitionArr(vector<int>& a, int low, int high) {
    int pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (a[j] < pivot) {
            ++i;
            int t = a[i]; a[i] = a[j]; a[j] = t;
        }
    }
    int t = a[i + 1]; a[i + 1] = a[high]; a[high] = t;
    return i + 1;
}

void quickSortHelper(vector<int>& a, int low, int high) {
    if (low >= high) return;
    int p = partitionArr(a, low, high);
    quickSortHelper(a, low, p - 1);
    quickSortHelper(a, p + 1, high);
}

void quickSort(vector<int>& a) {
    if (a.size() < 2) return;
    quickSortHelper(a, 0, (int)a.size() - 1);
}

// ==================== Searches ====================

// Linear search: O(n)
int linearSearch(const vector<int>& a, int target) {
    for (int i = 0; i < (int)a.size(); ++i) {
        if (a[i] == target) return i;
    }
    return -1;
}

// Binary search (recursive): O(log n), requires sorted input
int binarySearchHelper(const vector<int>& a, int target, int low, int high) {
    if (low > high) return -1;
    int mid = low + (high - low) / 2;
    if (a[mid] == target) return mid;
    if (a[mid] > target) return binarySearchHelper(a, target, low, mid - 1);
    return binarySearchHelper(a, target, mid + 1, high);
}

int binarySearch(const vector<int>& a, int target) {
    if (a.empty()) return -1;
    return binarySearchHelper(a, target, 0, (int)a.size() - 1);
}

// ==================== Benchmark helpers ====================

vector<int> generateRandom(int n) {
    vector<int> a;
    for (int i = 0; i < n; ++i) a.push_back(rand() % 10000);
    return a;
}

vector<int> generateSorted(int n) {
    vector<int> a;
    for (int i = 0; i < n; ++i) a.push_back(i);
    return a;
}

vector<int> generateReverse(int n) {
    vector<int> a;
    for (int i = n - 1; i >= 0; --i) a.push_back(i);
    return a;
}

bool isSorted(const vector<int>& a) {
    for (int i = 1; i < (int)a.size(); ++i)
        if (a[i - 1] > a[i]) return false;
    return true;
}

double timeSort(void (*sortFn)(vector<int>&), vector<int> data) {
    clock_t start = clock();
    sortFn(data);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC * 1000.0;
}

// ==================== TESTS ====================

int passed = 0;
int failed = 0;

void check(bool cond, const char* msg) {
    if (cond) ++passed;
    else { ++failed; cout << "FAIL: " << msg << "\n"; }
}

void testSorts() {
    vector<int> a;
    a.push_back(5); a.push_back(2); a.push_back(8);
    a.push_back(1); a.push_back(9); a.push_back(3);

    vector<int> t;

    t = a; bubbleSort(t);
    check(isSorted(t) && t.size() == a.size(), "bubble sorts");

    t = a; insertionSort(t);
    check(isSorted(t) && t.size() == a.size(), "insertion sorts");

    t = a; mergeSort(t);
    check(isSorted(t) && t.size() == a.size(), "merge sorts");

    t = a; quickSort(t);
    check(isSorted(t) && t.size() == a.size(), "quick sorts");

    // Empty and single-element
    vector<int> empty;
    bubbleSort(empty); check(empty.empty(), "bubble empty");
    vector<int> one;
    one.push_back(42);
    mergeSort(one); check(one.size() == 1 && one[0] == 42, "merge one");

    // Duplicates
    vector<int> dup;
    dup.push_back(3); dup.push_back(1); dup.push_back(3);
    dup.push_back(1); dup.push_back(2);
    quickSort(dup);
    check(isSorted(dup) && dup.size() == 5, "quick duplicates");

    // Already sorted (best case for bubble: Omega(n))
    vector<int> sorted;
    for (int i = 0; i < 100; ++i) sorted.push_back(i);
    t = sorted; bubbleSort(t);
    check(isSorted(t), "bubble already sorted");

    cout << "Sorts done\n";
}

void testSearch() {
    vector<int> a;
    for (int i = 0; i < 100; ++i) a.push_back(i * 2);  // 0,2,4,...,198

    check(linearSearch(a, 50) == 25, "linear found 50");
    check(linearSearch(a, 198) == 99, "linear found 198");
    check(linearSearch(a, 51) == -1, "linear missing 51");

    check(binarySearch(a, 50) == 25, "binary found 50");
    check(binarySearch(a, 198) == 99, "binary found 198");
    check(binarySearch(a, 0) == 0, "binary found 0");
    check(binarySearch(a, 51) == -1, "binary missing 51");
    check(binarySearch(a, -5) == -1, "binary below range");
    check(binarySearch(a, 999) == -1, "binary above range");

    vector<int> empty;
    check(linearSearch(empty, 5) == -1, "linear empty");
    check(binarySearch(empty, 5) == -1, "binary empty");

    cout << "Search done\n";
}

void testBenchmark() {
    cout << "\n--- Benchmark: sorting 2000 random ints ---\n";

    vector<int> data = generateRandom(2000);

    double tb = timeSort(bubbleSort, data);
    double ti = timeSort(insertionSort, data);
    double tm = timeSort(mergeSort, data);
    double tq = timeSort(quickSort, data);

    cout << "Bubble:    " << tb << " ms\n";
    cout << "Insertion: " << ti << " ms\n";
    cout << "Merge:     " << tm << " ms\n";
    cout << "Quick:     " << tq << " ms\n";

    // Verify all sorted
    vector<int> t = data; bubbleSort(t);
    check(isSorted(t), "bench bubble sorted");
    t = data; mergeSort(t);
    check(isSorted(t), "bench merge sorted");

    // Merge and quick should be faster than bubble on random data
    check(tm < tb + 1.0, "merge faster than bubble");
    check(tq < tb + 1.0, "quick faster than bubble");

    // Best-case: already sorted (bubble becomes O(n))
    cout << "\n--- Benchmark: sorting 2000 ALREADY SORTED ---\n";
    vector<int> sorted = generateSorted(2000);

    double tb2 = timeSort(bubbleSort, sorted);
    double tm2 = timeSort(mergeSort, sorted);
    cout << "Bubble (sorted): " << tb2 << " ms\n";
    cout << "Merge  (sorted): " << tm2 << " ms\n";

    check(tb2 <= tb + 0.1, "bubble Omega(n) on sorted");

    cout << "Benchmark done\n";
}

void testSearchBenchmark() {
    cout << "\n--- Benchmark: searching 50000 sorted ints ---\n";
    vector<int> data = generateSorted(50000);

    // Linear search for last element (worst case)
    clock_t start = clock();
    int idxL = linearSearch(data, 49999);
    clock_t end = clock();
    double tl = (double)(end - start) / CLOCKS_PER_SEC * 1000.0;

    start = clock();
    int idxB = binarySearch(data, 49999);
    end = clock();
    double tb = (double)(end - start) / CLOCKS_PER_SEC * 1000.0;

    cout << "Linear search:  " << tl << " ms (index " << idxL << ")\n";
    cout << "Binary search:  " << tb << " ms (index " << idxB << ")\n";

    check(idxL == 49999, "linear finds last");
    check(idxB == 49999, "binary finds last");
}

int main() {
    srand(12345);
    cout << "=== Member D tests ===\n";
    testSorts();
    testSearch();
    testBenchmark();
    testSearchBenchmark();
    cout << "\nPassed: " << passed << ", Failed: " << failed << "\n";
    return (failed == 0) ? 0 : 1;
}