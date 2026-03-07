#include <iostream>
#include <queue>
using namespace std;

// Huffman Tree Node
struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = NULL;
    }};

struct Compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;}};

void printCodes(Node* root, string str) {
    if (root == NULL)
        return;
    if (root->ch != '$')
        cout << root->ch << " : " << str << endl;
    printCodes(root->left, str + "0");
    printCodes(root->right, str + "1");
}

int main() {
    int n;
    cout << "Enter number of characters: ";
    cin >> n;

    char ch[20];
    int freq[20];

    for (int i = 0; i < n; i++) {
        cout << "Enter character and frequency: ";
        cin >> ch[i] >> freq[i];
    }
    priority_queue<Node*, vector<Node*>, Compare> minHeap;
    for (int i = 0; i < n; i++)
        minHeap.push(new Node(ch[i], freq[i]));
    while (minHeap.size() > 1) {
        Node* left = minHeap.top();
        minHeap.pop();
        Node* right = minHeap.top();
        minHeap.pop();
        Node* newNode = new Node('$', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;
        minHeap.push(newNode);
    }
    cout << "\nHuffman Codes:\n";
    printCodes(minHeap.top(), "");
    return 0;
}


