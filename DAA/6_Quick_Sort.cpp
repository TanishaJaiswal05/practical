#include <iostream>
#include <algorithm>
using namespace std;

int partitionArray(int arr[], int low, int high, int pivot) {
    int pIndex=low;
    for (int i=low; i<=high; i++) {
        if (arr[i]<=pivot) {
            swap(arr[pIndex],arr[i]);
            pIndex++;
        }
    }
    return pIndex-1;
}

void quickSort(int arr[], int low, int high) {
    if (low<high) {
        int pivot=arr[high];
        int pIndex=partitionArray(arr,low,high,pivot);
        quickSort(arr,low,pIndex-1);
        quickSort(arr,pIndex+1,high);
    }
}

int main() {
    int arr[7]={6,3,9,5,2,8,7};
    int n=7;
    quickSort(arr,0,n-1);
    cout << "The sorted array is: ";
    for (int i=0; i<n; i++) cout << arr[i] << " ";
    cout << endl;
    return 0;
}
