#include <iostream>
using namespace std;
int main() {
    int n1=0, n2=1, n3, number; 
    cout << "Enter the number of elements: ";
    cin >> number;
    if (number <= 0) { cout << "Enter a positive number."; return 0; }
    if (number >= 1) cout << n1 << " ";
    if (number >= 2) cout << n2 << " ";
    for (int i=2; i<number; ++i) {
        n3=n1+n2; 
        cout << n3 << " ";
        n1=n2; n2=n3;
    }
    cout << endl;
    return 0;
}
