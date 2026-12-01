
#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

// Structure of an AVL Tree node
struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
};

// Get the height of a node
int getHeight(Node* node) {
    if (node == NULL)
        return 0;

    return node->height;
}

// Get the balance factor
int getBalance(Node* node) {
    if (node == NULL)
        return 0;

    return getHeight(node->left) - getHeight(node->right);
}

// Create a new node
Node* createNode(int value) {
    Node* newNode = new Node();

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 1;

    return newNode;
}

// Right rotation (LL case)
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + max(getHeight(y->left),
                       getHeight(y->right));

    x->height = 1 + max(getHeight(x->left),
                       getHeight(x->right));

    return x;
}

// Left rotation (RR case)
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + max(getHeight(x->left),
                       getHeight(x->right));

    y->height = 1 + max(getHeight(y->left),
                       getHeight(y->right));

    return y;
}

// Insert a new value and balance the AVL Tree
Node* insert(Node* root, int value) {

    // Normal Binary Search Tree insertion
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    else {
        cout << "Duplicate values are not allowed.\n";
        return root;
    }

    // Update height
    root->height = 1 + max(getHeight(root->left),
                           getHeight(root->right));

    // Check balance factor
    int balance = getBalance(root);

    // LL Case
    if (balance > 1 && value < root->left->data) {
        cout << "LL imbalance detected. Performing right rotation.\n";
        return rightRotate(root);
    }

    // RR Case
    if (balance < -1 && value > root->right->data) {
        cout << "RR imbalance detected. Performing left rotation.\n";
        return leftRotate(root);
    }

    // LR Case
    if (balance > 1 && value > root->left->data) {
        cout << "LR imbalance detected. Performing left-right rotation.\n";

        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if (balance < -1 && value < root->right->data) {
        cout << "RL imbalance detected. Performing right-left rotation.\n";

        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Display values in ascending order
void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

// Display the tree structure
void displayTree(Node* root, int space = 0) {
    if (root == NULL)
        return;

    space += 5;

    displayTree(root->right, space);

    cout << endl;

    for (int i = 5; i < space; i++)
        cout << " ";

    cout << root->data << endl;

    displayTree(root->left, space);
}

// Read and validate an integer from the keyboard
bool readInteger(const string& prompt, int& number) {
    string line;
    cout << prompt;

    if (!getline(cin, line))
        return false;

    stringstream input(line);
    char extra;

    if (!(input >> number) || (input >> extra)) {
        cout << "Invalid input. Please enter a whole number.\n";
        return true;
    }

    return true;
}

// Main program
int main() {
    Node* root = NULL;
    int choice;
    int value;

    while (true) {
        cout << "\n========== AVL TREE MENU ==========\n";
        cout << "1. Insert a new value\n";
        cout << "2. Display values (Inorder)\n";
        cout << "3. Display tree structure\n";
        cout << "4. Exit\n";
        cout << "===================================\n";

        if (!readInteger("Enter your choice: ", choice)) {
            cout << "\nInput ended. Exiting program.\n";
            break;
        }

        if (choice == 1) {
            if (!readInteger("Enter the value to insert: ", value)) {
                cout << "\nInput ended. Exiting program.\n";
                break;
            }

            root = insert(root, value);
            cout << "Insertion completed.\n";
        }

        else if (choice == 2) {
            if (root == NULL) {
                cout << "The AVL Tree is empty. Insert values first.\n";
            } else {
                cout << "Inorder Traversal: ";
                inorder(root);
                cout << endl;
            }
        }

        else if (choice == 3) {
            if (root == NULL) {
                cout << "The AVL Tree is empty. Insert values first.\n";
            } else {
                cout << "\nAVL Tree Structure:\n";
                displayTree(root);
                cout << endl;
            }
        }

        else if (choice == 4) {
            cout << "\nExiting AVL Tree Program. Goodbye!\n";
            break;
        }

        else {
            cout << "Invalid choice! Please enter a number between 1 and 4.\n";
        }
    }

    return 0;
}