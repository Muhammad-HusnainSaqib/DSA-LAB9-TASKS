#include <iostream>
using namespace std;

struct Node {
    int value;
    int height;
    Node* left;
    Node* right;

    Node(int v) : value(v), height(0), left(0), right(0) {}
};

// Queue entries hold pointers to tree nodes for breadth-first traversal.
struct QueueNode {
    Node* treeNode;
    QueueNode* next;

    QueueNode(Node* p) : treeNode(p), next(0) {}
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;

public:
    Queue() : front(0), rear(0) {}

    bool isEmpty() { return front == 0; }

    void enqueue(Node* treeNode) {
        QueueNode* item = new QueueNode(treeNode);
        if (rear == 0) front = rear = item;
        else {
            rear->next = item;
            rear = item;
        }
    }

    Node* dequeue() {
        if (front == 0) return 0;
        QueueNode* oldFront = front;
        Node* result = oldFront->treeNode;
        front = front->next;
        if (front == 0) rear = 0;
        delete oldFront;
        return result;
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

Node* rebalance(Node* root) {
    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1) {
        if (getBalance(root->left) < 0)
            root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1) {
        if (getBalance(root->right) > 0)
            root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

Node* insert(Node* root, int value) {
    if (root == 0) return new Node(value);
    if (value < root->value) root->left = insert(root->left, value);
    else if (value > root->value) root->right = insert(root->right, value);
    else return root;
    return rebalance(root);
}

Node* minimumNode(Node* root) {
    while (root->left != 0) root = root->left;
    return root;
}

Node* deleteNode(Node* root, int value) {
    if (root == 0) return 0;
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
    return rebalance(root);
}

void printLevelOrder(Node* root) {
    if (root == 0) {
        cout << "Tree is empty.\n";
        return;
    }

    Queue q;
    q.enqueue(root);
    while (!q.isEmpty()) {
        Node* current = q.dequeue();
        cout << current->value << "(balance=" << getBalance(current) << ") ";
        if (current->left != 0) q.enqueue(current->left);
        if (current->right != 0) q.enqueue(current->right);
    }
    cout << endl;
}

bool allNodesBalanced(Node* root) {
    if (root == 0) return true;
    int balance = getBalance(root);
    if (balance < -1 || balance > 1) return false;
    return allNodesBalanced(root->left) && allNodesBalanced(root->right);
}

int main() {
    Node* root = 0;
    int insertValues[5] = {30, 20, 40, 10, 25};
    int i = 0;

    while (i < 5) {
        root = insert(root, insertValues[i]);
        i++;
    }

    root = deleteNode(root, 40);
    root = deleteNode(root, 10);

    cout << "Level order after five insertions and two deletions:\n";
    printLevelOrder(root);
    cout << "Every node has balance factor between -1 and 1: "
         << (allNodesBalanced(root) ? "Yes" : "No") << endl;
    return 0;
}

