#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

class Node {
    public:
        int freq;
        string symbol;
        Node *left, *right;
        Node(int f, string s) : freq(f), symbol(s), left(nullptr), right(nullptr) {}
};

struct Compare {
    bool operator()(Node* a, Node* b) { return a->freq > b->freq; }
};

void printCodes(Node* root, string code="") {
    if (root == nullptr) return;
    if (root->left == nullptr && root->right == nullptr) {
        cout << root->symbol << " -> " << (code.empty() ? "0" : code) << endl;
        return;
    }
    printCodes(root->left, code+"0");
    printCodes(root->right, code+"1");
}

void deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    cout << "----- Huffman Coding -----" << endl;
    int n;
    cout << "Enter the number of characters: ";
    cin >> n;
    if (n <= 0) { 
        cout << "Number of characters must be positive." << endl; 
        return 0; 
    }

    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (int i=0; i<n; i++) {
        string ch; int f;
        cout << "Enter character " << i+1 << ": ";
        cin >> ch;
        cout << "Enter frequency of '" << ch << "': ";
        cin >> f;
        if (f < 0) { 
            cout << "Frequency cannot be negative." << endl; return 0; }
        pq.push(new Node(f, ch));
    }

    while (pq.size() > 1) {
        Node* left=pq.top(); 
        pq.pop();
        Node* right=pq.top(); 
        pq.pop();
        Node* parent=new Node(left->freq+right->freq, left->symbol+right->symbol);
        parent->left=left;
        parent->right=right;
        pq.push(parent);
    }

    cout << "\\nHuffman Codes for each character:\\n";
   
    Node* root=pq.top();
    printCodes(root);
    deleteTree(root);
    return 0;
}
