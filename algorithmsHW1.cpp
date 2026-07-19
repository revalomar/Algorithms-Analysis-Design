#include <iostream>
#include <vector>
#include <cstdlib>  
#include <chrono>  
 using namespace std;
using namespace std::chrono;
 
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

         while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

 void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

     vector<int> L(n1);
    vector<int> R(n2);

     for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

     int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

     while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

 void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

         mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

         merge(arr, left, mid, right);
    }
}

int main() {
     vector<int> sizes = { 10, 100, 1000, 10000, 100000 };

    cout << "n\tInsertion Sort (us)\tMerge Sort (us)" << endl;
    cout << "------------------------------------------------" << endl;

    for (int n : sizes) {
         vector<int> original_arr(n);
        for (int i = 0; i < n; i++) {
            original_arr[i] = rand();
        }

         vector<int> arr1 = original_arr;
         auto start1 = high_resolution_clock::now();
        insertionSort(arr1);
        auto stop1 = high_resolution_clock::now();
        auto duration1 = duration_cast<microseconds>(stop1 - start1);

         vector<int> arr2 = original_arr;
         auto start2 = high_resolution_clock::now();
        mergeSort(arr2, 0, n - 1);
        auto stop2 = high_resolution_clock::now();
        auto duration2 = duration_cast<microseconds>(stop2 - start2);

        cout << n << "\t" << duration1.count() <<  "\t\t\t" << duration2.count() << endl;
    }

    return 0;
}