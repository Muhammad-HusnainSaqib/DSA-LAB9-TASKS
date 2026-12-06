#include <iostream>
using namespace std;

struct Node {
    int value;
    int height;
    Node* left;
    Node* right;

    Node(int v) : value(v), height(0), left(0), right(0) {}
};

int nodeHeight(Node* root) {
    return root == 0 ? -1 : root->height;
}

int maximum(int a, int b) {
    return a > b ? a : b;
}

void updateHeight(Node* root) {
    root->height = 1 + maximum(nodeHeight(root->left), nodeHeight(root->right));
}

int getBalance(Node* root) {
    if (root == 0) return 0;
    return nodeHeight(root->left) - nodeHeight(root->right);
}

Node* rightRotate(Node* oldRoot) {
    Node* newRoot = oldRoot->left;
    Node* middleSubtree = newRoot->right;

    newRoot->right = oldRoot;
    oldRoot->left = middleSubtree;

    updateHeight(oldRoot);
    updateHeight(newRoot);
    return newRoot;
}

Node* leftRotate(Node* oldRoot) {
    Node* newRoot = oldRoot->right;
    Node* middleSubtree = newRoot->left;

    newRoot->left = oldRoot;
    oldRoot->right = middleSubtree;

    updateHeight(oldRoot);
    updateHeight(newRoot);
    return newRoot;
}

Node* insert(Node* root, int value) {
    if (root == 0) return new Node(value);

    if (value < root->value) root->left = insert(root->left, value);
    else if (value > root->value) root->right = insert(root->right, value);
    else return root;

    updateHeight(root);
    int balance = getBalance(root);

    // Right-Right case: rotate the unbalanced node to the left.
    if (balance < -1 && value > root->right->value) {
        cout << "Right-Right imbalance at " << root->value << endl;
        return leftRotate(root);
    }

    // Left-Left case: rotate the unbalanced node to the right.
    if (balance > 1 && value < root->left->value) {
        cout << "Left-Left imbalance at " << root->value << endl;
        return rightRotate(root);
    }

    return root;
}

void printInorder(Node* root) {
    if (root == 0) return;
    printInorder(root->left);
    cout << root->value << " ";
    printInorder(root->right);
}

void runExample(const char* title, int first, int second, int third) {
    Node* root = 0;
    cout << title << endl;
    root = insert(root, first);
    root = insert(root, second);
    root = insert(root, third);
    cout << "Balanced root: " << root->value << endl;
    cout << "Inorder: ";
    printInorder(root);
    cout << "\nRoot balance factor: " << getBalance(root) << "\n\n";
}

int main() {
    runExample("Sequence {30, 35, 45}:", 30, 35, 45);
    runExample("Sequence {13, 10, 5}:", 13, 10, 5);
    return 0;
}

