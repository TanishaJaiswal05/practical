#include <iostream>
using namespace std;
void printFibonacci(int n) {
    static int n1=0, n2=1, n3; //base case
    if (n > 0) {
        n3=n1+n2; n1=n2; n2=n3;
        cout << n3 << " ";
        printFibonacci(n-1);
    }
}
int main() {
    int n;
    cout << "Enter the number of elements: ";
    cin >> n;
    if (n <= 0) { 
        cout << "Enter a positive number."; 
        return 0; 
    }
    cout << "Fibonacci Series: ";
    if (n == 1) {
        cout << "0";
    }
    else {
        cout << "0 1 ";
        printFibonacci(n - 2);
    }
    cout << endl;
    return 0;
}
