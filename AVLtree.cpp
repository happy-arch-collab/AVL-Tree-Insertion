#include <iostream>
#include <algorithm>
using namespace std;

// Create a node
struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
};

// Get the height of the node
int getHeight(Node* node) {
    if (node == nullptr) 
    return 0;
    return node->height;
}

// Calculate the balance factor of the node
int getBalance(Node* node) {
    if (node == nullptr)  
    return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Create a new node
Node* createNode(int data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->height = 1;
    return newNode;
}

// Perform right rotation (LL Case)
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Update heights
    y->height = 1 + max(getHeight(y->left), 
                getHeight(y->right));

    return x;
}

// Perform left rotation (RR Case)
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    //Perform rotation
    y->left = x;
    x->right = T2;

    //Update heights
    x->height = 1 + max(getHeight(x->left), 
                getHeight(x->right));
    y->height = 1 + max(getHeight(y->left), 
                getHeight(y->right));

    return y;
}

// Insert a new value and balance the tree
Node* insertNode(Node* node, int data) {
    
    //Normmal BST insertion
    if (node == nullptr) 
        return createNode(data);

    if (data < node->data) 
        node->left = insertNode(node->left, data);

    else if (data > node->data) 
        node->right = insertNode(node->right, data);

    else 
        return node; // Duplicate keys are not allowed

    // Update height
    node->height = 1 + max(getHeight(node->left), 
                   getHeight(node->right));

    // Calculate the balannce factor
    int balance = getBalance(node);

    // If this node becomes unbalanced, then there are 4 cases to correct the imbalance

    // LL Case
    if (balance > 1 && data < node->left->data)
        return rotateRight(node);

    // RR Case
    if (balance < -1 && data > node->right->data)
        return rotateLeft(node);

    // LR Case
    if (balance > 1 && data > node->left->data) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // RLCase
    if (balance < -1 && data < node->right->data) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    // Return the (unchanged) node pointer
    return node;
}

// Display the tree using in-order traversal
void inorder(Node* root) {
    if (root != nullptr) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

// Display the tree sideways
void displayTree(Node* root, int space = 0) {
    if (root == nullptr) 
        return;

    space += 5;

    displayTree(root->right, space);

    cout << endl;
    for (int i = 5; i < space; i++) 
        cout << " ";
    cout << root->data << "\n";

    displayTree(root->left, space);
}

// Main function
int main() {
    Node* root = nullptr;

    int values[] = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};
    int n = sizeof(values) / sizeof(values[0]);

    // Insert the initial values
    for (int i = 0; i < n; i++) {
        root = insertNode(root, values[i]);
    }

    cout << "\nAVL Tree before inserting 44:\n";
    displayTree(root);

    // Insert the new value 
    root = insertNode(root, 44);

    cout << "\nAVL Tree after inserting 44:\n";
    displayTree(root);

    cout << "\nIn-order traversal of the AVL tree:\n";
    inorder(root);

    cout << endl;

    return 0;
}