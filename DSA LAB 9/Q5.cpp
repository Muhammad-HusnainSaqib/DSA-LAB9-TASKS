#include <iostream>
using namespace std;

struct Node {
    int value;
    int height;
    Node* left;
    Node* right;

    Node(int v) : value(v), height(0), left(0), right(0) {}
};

int nodeHeight(Node* root) { return root == 0 ? -1 : root->height; }
int maximum(int a, int b) { return a > b ? a : b; }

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

    if (balance > 1 && value < root->left->value)
        return rightRotate(root); // LL
    if (balance < -1 && value > root->right->value)
        return leftRotate(root); // RR
    if (balance > 1 && value > root->left->value) { // LR
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && value < root->right->value) { // RL
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

Node* minimumNode(Node* root) {
    while (root->left != 0) root = root->left;
    return root;
}

Node* deleteNode(Node* root, int value) {
    if (root == 0) return 0;

    // First perform the ordinary BST deletion.
    if (value < root->value) root->left = deleteNode(root->left, value);
    else if (value > root->value) root->right = deleteNode(root->right, value);
    else {
        if (root->left == 0 || root->right == 0) {
            Node* child = root->left != 0 ? root->left : root->right;
            delete root;
            return child;
        }

        Node* successor = minimumNode(root->right);
        root->value = successor->value;
        root->right = deleteNode(root->right, successor->value);
    }

    // Update height, then restore AVL balance for all four cases.
    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root); // LL
    if (balance > 1 && getBalance(root->left) < 0) { // LR
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root); // RR
    if (balance < -1 && getBalance(root->right) > 0) { // RL
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void printInorder(Node* root) {
    if (root == 0) return;
    printInorder(root->left);
    cout << root->value << "(h=" << root->height
         << ", bf=" << getBalance(root) << ") ";
    printInorder(root->right);
}

int main() {
    Node* root = 0;
    int values[9] = {50, 30, 70, 20, 40, 60, 80, 35, 45};
    int i = 0;

    while (i < 9) {
        root = insert(root, values[i]);
        i++;
    }

    cout << "Before deletion: ";
    printInorder(root);
    cout << endl;

    root = deleteNode(root, 20);
    root = deleteNode(root, 70);

    cout << "After deleting 20 and 70: ";
    printInorder(root);
    cout << endl;
    cout << "New root: " << root->value << endl;
    return 0;
}

