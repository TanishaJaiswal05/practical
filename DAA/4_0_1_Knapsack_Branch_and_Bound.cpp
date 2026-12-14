#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
using namespace std;

struct Item { 
    float weight; 
    int value; 
};
struct Node { 
    int level, profit; 
    float weight; 
    double bound; 
};

bool cmp(Item a, Item b) {
    return (double)a.value/a.weight > (double)b.value/b.weight;
}

double calculateBound(const Node& u, int n, int W, const Item arr[]) {
    if (u.weight >= W) return 0;
    double profitBound=u.profit;
    float totalWeight=u.weight;
    int j=u.level+1;
    while (j<n && totalWeight+arr[j].weight<=W) {
        totalWeight+=arr[j].weight;
        profitBound+=arr[j].value;
        j++;
    }
    if (j<n)
        profitBound+=(W-totalWeight)*((double)arr[j].value/arr[j].weight);
    return profitBound;
}

struct CompareBound {
    bool operator()(const Node& a, const Node& b) const {
        return a.bound < b.bound;
    }
};

int knapsack(int W, Item arr[], int n) {
    sort(arr,arr+n,cmp);
    priority_queue<Node,vector<Node>,CompareBound> pq;
    Node root={-1,0,0,0};
    root.bound=calculateBound(root,n,W,arr);
    pq.push(root);
    int maxProfit=0;

    while (!pq.empty()) {
        Node u=pq.top(); 
        pq.pop();
        if (u.bound<=maxProfit || u.level==n-1) continue;
        int next=u.level+1;

        Node include;
        include.level=next;
        include.weight=u.weight+arr[next].weight;
        include.profit=u.profit+arr[next].value;
        if (include.weight<=W && include.profit>maxProfit)
            maxProfit=include.profit;
        include.bound=calculateBound(include,n,W,arr);
        if (include.bound>maxProfit) pq.push(include);

        Node exclude;
        exclude.level=next;
        exclude.weight=u.weight;
        exclude.profit=u.profit;
        exclude.bound=calculateBound(exclude,n,W,arr);
        if (exclude.bound>maxProfit) pq.push(exclude);
    }
    return maxProfit;
}

int main() {
    int n,W;
    cout << "Enter the number of items: ";
    cin >> n;
    if (n<=0 || n>100) { cout << "Enter between 1 and 100 items." << endl; return 0; }
    Item arr[100];
    for (int i=0; i<n; i++) {
        cout << "Enter weight of item " << i+1 << ": ";
        cin >> arr[i].weight;
        cout << "Enter profit of item " << i+1 << ": ";
        cin >> arr[i].value;
        if (arr[i].weight<=0 || arr[i].value<0) {
            cout << "Weight must be positive and profit non-negative." << endl;
            return 0;
        }
    }
    cout << "Enter knapsack capacity: ";
    cin >> W;
    if (W<0) { cout << "Capacity cannot be negative." << endl; return 0; }
    cout << "Maximum profit = " << knapsack(W,arr,n) << endl;
    return 0;
}
