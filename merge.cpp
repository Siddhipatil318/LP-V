#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// ---------------- MERGE FUNCTION ----------------
vector<int> merge(vector<int>& left, vector<int>& right) {
    vector<int> result;
    int i = 0, j = 0;

    while (i < left.size() && j < right.size()) {
        if (left[i] < right[j]) result.push_back(left[i++]);
        else result.push_back(right[j++]);
    }

    while (i < left.size()) result.push_back(left[i++]);
    while (j < right.size()) result.push_back(right[j++]);

    return result;
}

// ---------------- SEQUENTIAL MERGE SORT ----------------
vector<int> mergeSort(vector<int> arr) {
    if (arr.size() <= 1) return arr;

    int mid = arr.size() / 2;

    vector<int> left(arr.begin(), arr.begin() + mid);
    vector<int> right(arr.begin() + mid, arr.end());

    left = mergeSort(left);
    right = mergeSort(right);

    return merge(left, right);
}

// ---------------- PARALLEL MERGE SORT ----------------
vector<int> parallelMergeSort(vector<int> arr) {
    if (arr.size() <= 1000)
        return mergeSort(arr);

    int mid = arr.size() / 2;

    vector<int> left(arr.begin(), arr.begin() + mid);
    vector<int> right(arr.begin() + mid, arr.end());

    vector<int> sortedLeft, sortedRight;

    #pragma omp parallel
    {
        #pragma omp single nowait
        {
            #pragma omp task shared(sortedLeft)
            sortedLeft = parallelMergeSort(left);

            #pragma omp task shared(sortedRight)
            sortedRight = parallelMergeSort(right);

            #pragma omp taskwait
        }
    }

    return merge(sortedLeft, sortedRight);
}

// ---------------- MAIN ----------------
int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);

    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    vector<int> temp;

    cout << fixed << setprecision(8);

    // ---------------- SEQUENTIAL ----------------
    temp = arr;
    auto start = high_resolution_clock::now();
    temp = mergeSort(temp);
    auto end = high_resolution_clock::now();

    cout << "\nSequential Merge Sort Time: "
         << duration_cast<duration<double>>(end - start).count()
         << " sec\n";

    // ---------------- PARALLEL ----------------
    temp = arr;
    start = high_resolution_clock::now();
    temp = parallelMergeSort(temp);
    end = high_resolution_clock::now();

    cout << "Parallel Merge Sort Time: "
         << duration_cast<duration<double>>(end - start).count()
         << " sec\n";

    return 0;
}