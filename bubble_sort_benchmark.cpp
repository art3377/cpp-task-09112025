#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

// Comparison functions
bool compare_asc(int a, int b) {
    return a < b;
}

bool compare_desc(int a, int b) {
    return a > b;
}

// Generic bubble sort function
void bubble_sort(int* arr, size_t n, bool (*cmp)(int, int)) {
    if (!arr || n < 2) return;
    for (size_t i = 0; i < n - 1; ++i) {
        for (size_t j = 0; j < n - i - 1; ++j) {
            if (cmp(arr[j + 1], arr[j])) {
                std::swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void bubble_sort(std::vector<int>& vec, bool (*cmp)(int, int)) {
    bubble_sort(vec.data(), vec.size(), cmp);
}

// Data generators
std::vector<int> generateRandom(int n) {
    std::vector<int> arr(n);
    for (int& x : arr) x = rand();
    return arr;
}

std::vector<int> generateReverseSorted(int n) {
    std::vector<int> arr(n);
    for (int i = 0; i < n; i++) arr[i] = n - i;
    return arr;
}

std::vector<int> generateSorted(int n) {
    std::vector<int> arr(n);
    for (int i = 0; i < n; i++) arr[i] = i + 1;
    return arr;
}

// Measures bubble sort time in milliseconds
double timeBubbleSort(std::vector<int> arr, bool (*cmp)(int,int)) {
    auto start = std::chrono::high_resolution_clock::now();
    bubble_sort(arr, cmp);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> diff = end - start;
    return diff.count();
}

int main() {
    srand(time(nullptr));
    std::vector<int> sizes = {1000, 5000, 10000}; // Smaller sizes due to bubble sort performance

    std::ofstream fout("bubble_sort_times.csv");
    fout << "size,random,reverse_sorted,sorted\n";

    for (int n : sizes) {
        auto arr1 = generateRandom(n);
        auto arr2 = generateReverseSorted(n);
        auto arr3 = generateSorted(n);

        double t1 = timeBubbleSort(arr1, compare_asc);
        double t2 = timeBubbleSort(arr2, compare_asc);
        double t3 = timeBubbleSort(arr3, compare_asc);

        // Write results to CSV
        fout << n << "," << t1 << "," << t2 << "," << t3 << "\n";

        std::cout << "Size " << n << ": " << t1 << " ms (random), "
                  << t2 << " ms (reverse), " << t3 << " ms (sorted)\n";
    }

    fout.close();
    return 0;
}