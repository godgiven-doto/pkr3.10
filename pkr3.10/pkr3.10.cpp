#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Node structure
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

// --- Subroutines for Data Management ---

// Function to insert a node as in a simple binary tree (not BST) to ensure it's unbalanced
Node* insertUnbalanced(Node* root, int value) {
    if (root == nullptr) return new Node(value);

    // Always prefer the left side to create a "skewed" (unbalanced) tree
    if (root->left == nullptr) root->left = new Node(value);
    else if (root->right == nullptr) root->right = new Node(value);
    else root->left = insertUnbalanced(root->left, value);

    return root;
}

// Function to read values from file and build a tree
Node* buildTreeFromFile(string filename) {
    ifstream file(filename);
    Node* root = nullptr;
    int value;
    if (file.is_open()) {
        while (file >> value) {
            root = insertUnbalanced(root, value);
        }
        file.close();
    }
    return root;
}

// Function to search for a node
Node* findNode(Node* root, int key) {
    if (root == nullptr || root->data == key) return root;
    Node* leftSearch = findNode(root->left, key);
    if (leftSearch != nullptr) return leftSearch;
    return findNode(root->right, key);
}

// Helper for balancing: collect nodes in sorted order
void collectNodes(Node* root, vector<Node*>& nodes) {
    if (root == nullptr) return;
    collectNodes(root->left, nodes);
    nodes.push_back(root);
    collectNodes(root->right, nodes);
}

// Helper for balancing: build a balanced tree
Node* buildBalanced(vector<Node*>& nodes, int start, int end) {
    if (start > end) return nullptr;
    int mid = (start + end) / 2;
    Node* root = nodes[mid];
    root->left = buildBalanced(nodes, start, mid - 1);
    root->right = buildBalanced(nodes, mid + 1, end);
    return root;
}

// Function to balance the tree
Node* rebalanceTree(Node* root) {
    vector<Node*> nodes;
    collectNodes(root, nodes);
    // Sort nodes to treat it like a BST for a perfectly balanced result
    sort(nodes.begin(), nodes.end(), [](Node* a, Node* b) {
        return a->data < b->data;
        });
    return buildBalanced(nodes, 0, (int)nodes.size() - 1);
}

// Function to delete a specific node
Node* deleteLeaf(Node* root, int key) {
    if (root == nullptr) return nullptr;
    if (root->data == key) {
        delete root;
        return nullptr;
    }
    root->left = deleteLeaf(root->left, key);
    root->right = deleteLeaf(root->right, key);
    return root;
}

// Function to print the tree
void displayTree(Node* root, int level = 0) {
    if (root == nullptr) return;
    displayTree(root->right, level + 1);
    for (int i = 0; i < level; i++) cout << "    ";
    cout << root->data << endl;
    displayTree(root->left, level + 1);
}

// --- Menu ---

void printMenu() {
    cout << "\n--- TREE OPERATIONS MENU ---\n";
    cout << "1. Load Unbalanced Tree from File\n";
    cout << "2. Display Current Tree\n";
    cout << "3. Balance Tree\n";
    cout << "4. Add Node Manually\n";
    cout << "5. Search for Node\n";
    cout << "6. Delete Node\n";
    cout << "0. Exit\n";
    cout << "Choice: ";
}

int main() {
    Node* root = nullptr;
    int choice, val;
    string filename = "data.txt";

    do {
        printMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            root = buildTreeFromFile(filename);
            cout << "Tree loaded from " << filename << endl;
            break;
        case 2:
            if (root) displayTree(root);
            else cout << "Tree is empty.\n";
            break;
        case 3:
            root = rebalanceTree(root);
            cout << "Tree rebalanced.\n";
            break;
        case 4:
            cout << "Value: "; cin >> val;
            root = insertUnbalanced(root, val);
            break;
        case 5:
            cout << "Search value: "; cin >> val;
            if (findNode(root, val)) cout << "Found!\n";
            else cout << "Not found.\n";
            break;
        case 6:
            cout << "Delete value: "; cin >> val;
            root = deleteLeaf(root, val);
            break;
        }
    } while (choice != 0);

    return 0;
}