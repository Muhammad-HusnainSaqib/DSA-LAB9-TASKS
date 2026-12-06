#include <iostream>
using namespace std;

// BST nodes contain the original database values.
struct Node {
    int value;
    Node* left;
    Node* right;

    Node(int v) : value(v), left(0), right(0) {}
};

// The linked list is kept in sorted order by an inorder traversal.
struct ListNode {
    int value;
    ListNode* next;

    ListNode(int v) : value(v), next(0) {}
};

void appendValue(Node* root, ListNode*& head, ListNode*& tail, int& count) {
    if (root == 0) return;

    appendValue(root->left, head, tail, count);

    ListNode* item = new ListNode(root->value);
    if (head == 0) head = item;
    else tail->next = item;
    tail = item;
    count++;

    appendValue(root->right, head, tail, count);
}

// Consume n list elements in order to create a balanced subtree.
Node* buildBalancedTree(ListNode*& current, int n) {
    if (n <= 0) return 0;

    int leftCount = n / 2;
    Node* leftTree = buildBalancedTree(current, leftCount);

    Node* root = new Node(current->value);
    current = current->next;
    root->left = leftTree;
    root->right = buildBalancedTree(current, n - leftCount - 1);
    return root;
}

Node* balanceExistingBST(Node* root) {
    ListNode* head = 0;
    ListNode* tail = 0;
    int count = 0;

    appendValue(root, head, tail, count);
    return buildBalancedTree(head, count);
}

int height(Node* root) {
    if (root == 0) return -1;
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

void printInorder(Node* root) {
    if (root == 0) return;
    printInorder(root->left);
    cout << root->value << " ";
    printInorder(root->right);
}

int main() {
    // This insertion order makes a right-skewed BST.
    Node* oldRoot = new Node(10);
    oldRoot->right = new Node(20);
    oldRoot->right->right = new Node(30);
    oldRoot->right->right->right = new Node(40);
    oldRoot->right->right->right->right = new Node(50);

    cout << "Original tree height: " << height(oldRoot) << endl;
    cout << "Values: ";
    printInorder(oldRoot);
    cout << endl;

    Node* balancedRoot = balanceExistingBST(oldRoot);
    cout << "Balanced tree height: " << height(balancedRoot) << endl;
    cout << "Values after balancing: ";
    printInorder(balancedRoot);
    cout << endl;

    return 0;
}

