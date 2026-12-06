#include <iostream>
using namespace std;

// Each dictionary entry has an integer key and its associated word.
struct Node {
    int key;
    char word[40];
    int height;
    Node* left;
    Node* right;

    Node(int k, const char* text) : key(k), height(0), left(0), right(0) {
        int i = 0;
        while (text[i] != '\0' && i < 39) {
            word[i] = text[i];
            i++;
        }
        word[i] = '\0';
    }
};

int nodeHeight(Node* root) { return root == 0 ? -1 : root->height; }
int maximum(int a, int b) { return a > b ? a : b; }

void updateHeight(Node* root) {
    root->height = 1 + maximum(nodeHeight(root->left), nodeHeight(root->right));
}

int getBalance(Node* root) {
    return root == 0 ? 0 : nodeHeight(root->left) - nodeHeight(root->right);
}

Node* rightRotate(Node* oldRoot) {
    Node* newRoot = oldRoot->left;
    oldRoot->left = newRoot->right;
    newRoot->right = oldRoot;
    updateHeight(oldRoot);
    updateHeight(newRoot);
    return newRoot;
}

Node* leftRotate(Node* oldRoot) {
    Node* newRoot = oldRoot->right;
    oldRoot->right = newRoot->left;
    newRoot->left = oldRoot;
    updateHeight(oldRoot);
    updateHeight(newRoot);
    return newRoot;
}

Node* insert(Node* root, int key, const char* word) {
    if (root == 0) return new Node(key, word);

    if (key < root->key) root->left = insert(root->left, key, word);
    else if (key > root->key) root->right = insert(root->right, key, word);
    else return root;

    updateHeight(root);
    int balance = getBalance(root);

    // Left-Right: rotate the left child left, then rotate this node right.
    if (balance > 1 && key > root->left->key) {
        cout << "Left-Right imbalance at key " << root->key << endl;
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Right-Left: rotate the right child right, then rotate this node left.
    if (balance < -1 && key < root->right->key) {
        cout << "Right-Left imbalance at key " << root->key << endl;
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    // Single rotations handle the LL and RR cases as well.
    if (balance > 1 && key < root->left->key) return rightRotate(root);
    if (balance < -1 && key > root->right->key) return leftRotate(root);
    return root;
}

void printInorder(Node* root) {
    if (root == 0) return;
    printInorder(root->left);
    cout << root->key << "=" << root->word << " ";
    printInorder(root->right);
}

int main() {
    Node* root = 0;
    root = insert(root, 13, "mango");
    root = insert(root, 10, "apple");
    root = insert(root, 11, "banana");

    cout << "Final root key: " << root->key << endl;
    cout << "Word at the root: " << root->word << endl;
    cout << "Dictionary entries in key order: ";
    printInorder(root);
    cout << endl;
    return 0;
}

