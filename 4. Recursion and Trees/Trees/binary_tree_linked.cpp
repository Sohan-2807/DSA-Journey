#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

int countNodes(Node* root) {
    if (root == nullptr) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

bool isComplete(Node* root, int index, int totalNodes) {
    if (root == nullptr) return true;
    if (index >= totalNodes) return false;
    return isComplete(root->left, 2 * index + 1, totalNodes) &&
           isComplete(root->right, 2 * index + 2, totalNodes);
}

void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int main() {
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);

    int total = countNodes(root);
    cout << "In-order traversal: ";
    inorder(root);
    cout << "\nTotal nodes: " << total << "\n";
    cout << "Is complete binary tree: " << (isComplete(root, 0, total) ? "Yes" : "No") << "\n";

    return 0;
}
