#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

void merge(vector<int>& arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<int> L(arr.begin() + l, arr.begin() + m + 1);
    vector<int> R(arr.begin() + m + 1, arr.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while(i < n1 && j < n2) {
        if(L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while(i < n1) arr[k++] = L[i++];
    while(j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<int>& arr, int l, int r) {
    if(l >= r) return;
    int m = l + (r-l)/2;
    mergeSort(arr, l, m);
    mergeSort(arr, m+1, r);
    merge(arr, l, m, r);
}

vector<int> generateRandom(int n) {
    vector<int> arr(n);
    for(int &x : arr) x = rand();
    return arr;
}

vector<int> generateReverseSorted(int n) {
    vector<int> arr(n);
    for(int i = 0; i < n; i++) arr[i] = n - i;
    return arr;
}

vector<int> generateSorted(int n) {
    vector<int> arr(n);
    for(int i = 0; i < n; i++) arr[i] = i+1;
    return arr;
}

double timeMergeSort(vector<int> arr) {
    auto start = chrono::high_resolution_clock::now();
    mergeSort(arr, 0, arr.size() - 1);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> diff = end - start;
    return diff.count();
}

int main() {
    srand(time(nullptr));
    vector<int> sizes = {1000, 10000, 50000, 100000, 500000};
    ofstream fout("merge_sort_times.csv");
    fout << "size,random,reverse_sorted,sorted\n";
    for (int n : sizes) {
        auto arr1 = generateRandom(n);
        auto arr2 = generateReverseSorted(n);
        auto arr3 = generateSorted(n);

        double t1 = timeMergeSort(arr1);
        double t2 = timeMergeSort(arr2);
        double t3 = timeMergeSort(arr3);

        fout << n << "," << t1 << "," << t2 << "," << t3 << "\n";
        cout << "Size " << n << ": " << t1 << " ms (random), "
             << t2 << " ms (reverse), " << t3 << " ms (sorted)\n";
    }
    fout.close();
    return 0;
}
