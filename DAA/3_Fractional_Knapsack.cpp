#include <iostream>
#include <algorithm>
using namespace std;

struct Item {
    int value, weight;
    Item(int v, int w) : value(v), weight(w) {}
};

bool cmp(Item a, Item b) {
    return (double)a.value/a.weight > (double)b.value/b.weight;
}

double fractionalKnapsack(int W, Item arr[], int N) {
    sort(arr, arr+N, cmp);
    double finalValue=0.0;
    for (int i=0; i<N && W>0; i++) {
        if (arr[i].weight <= W) {
            W -= arr[i].weight;
            finalValue += arr[i].value;
        } else {
            finalValue += arr[i].value*((double)W/arr[i].weight);
            W=0;
        }
    }
    return finalValue;
}

int main() {
    int W=50;
    Item arr[]={{60,10},{100,20},{120,30}};
    int N=sizeof(arr)/sizeof(arr[0]);
    cout << "Maximum value we can obtain = "
         << fractionalKnapsack(W,arr,N) << endl;
    return 0;
}
