#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <vector>
using namespace std;

void bubbleSort(vector<int>& a);
void insertionSort(vector<int>& a);
void mergeSort(vector<int>& a);
void quickSort(vector<int>& a);
int linearSearch(const vector<int>& a, int t);
int binarySearch(const vector<int>& a, int t);

#endif