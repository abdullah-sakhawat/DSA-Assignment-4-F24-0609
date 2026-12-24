#include <iostream>
#include <ctime>
using namespace std;

const int TOTAL = 10;
const int RR = 9;

struct Node {
    int key;
    Node* left;
    Node* right;
};

Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->key = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insertNode(Node* root, int value) {
    if (root == NULL)
        return createNode(value);

    if (value < root->key)
        root->left = insertNode(root->left, value);
    else if (value > root->key)
        root->right = insertNode(root->right, value);

    return root;
}

bool searchNode(Node* root, int value) {
    if (root == NULL)
        return false;

    if (root->key == value)
        return true;

    if (value < root->key)
        return searchNode(root->left, value);

    return searchNode(root->right, value);
}

Node* findMinimum(Node* root) {
    while (root != NULL && root->left != NULL)
        root = root->left;

    return root;
}

Node* findMaximum(Node* root) {
    while (root != NULL && root->right != NULL)
        root = root->right;

    return root;
}

Node* deleteNode(Node* root, int value) {
    if (root == NULL)
        return root;

    if (value < root->key)
        root->left = deleteNode(root->left, value);

    else if (value > root->key)
        root->right = deleteNode(root->right, value);

    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = findMinimum(root->right);
        root->key = temp->key;
        root->right = deleteNode(root->right, temp->key);
    }

    return root;
}

void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

void preorder(Node* root) {
    if (root == NULL)
        return;

    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);
    cout << root->key << " ";
}

int height(Node* root) {
    if (root == NULL)
        return -1;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    return 1 + (leftHeight > rightHeight ?
                leftHeight : rightHeight);
}

void displayTree(Node* root, int space = 0) {
    if (root == NULL)
        return;

    space += 5;

    displayTree(root->right, space);

    cout << endl;
    for (int i = 5; i < space; i++)
        cout << " ";

    cout << root->key << endl;

    displayTree(root->left, space);
}

void freeTree(Node* root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    time_t now = time(0);
    tm* localTime = localtime(&now);

    cout << "========================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "              ASSIGNMENT 4\n";
    cout << "========================================\n";
    cout << "Student Name: Abdullah Sakhawat\n";
    cout << "Roll Number: F24-0609\n";
    cout << "Assignment: Binary Search Tree\n";
    cout << "Date and Time: " << asctime(localTime);
    cout << "========================================\n";

    int keys[TOTAL];

    cout << "\n--- GENERATED BST KEYS ---\n";

    for (int i = 0; i < TOTAL; i++) {
        keys[i] = (RR + 13 * i) % 100;
        cout << "Key " << i << " = " << keys[i] << endl;
    }

    Node* root = NULL;

    cout << "\n--- INSERTING KEYS ---\n";

    for (int i = 0; i < TOTAL; i++) {
        root = insertNode(root, keys[i]);
        cout << "Inserted: " << keys[i] << endl;
    }

    cout << "\n--- ORIGINAL BST STRUCTURE ---\n";
    cout << "(Right side appears above, left side below)\n";
    displayTree(root);

    cout << "\n--- TREE TRAVERSALS ---\n";

    cout << "Inorder: ";
    inorder(root);

    cout << "\nPreorder: ";
    preorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    cout << "\n\n--- MINIMUM AND MAXIMUM ---\n";

    Node* minimum = findMinimum(root);
    Node* maximum = findMaximum(root);

    cout << "Smallest Key: " << minimum->key << endl;
    cout << "Largest Key: " << maximum->key << endl;

    cout << "\n--- TREE HEIGHT ---\n";
    cout << "Height (in edges): " << height(root) << endl;

    cout << "\n--- SEARCH OPERATION ---\n";
    cout << "Searching for Key 5: " << keys[5] << endl;

    if (searchNode(root, keys[5]))
        cout << "Key found successfully.\n";
    else
        cout << "Key not found.\n";

    cout << "\n--- DELETING ORIGINAL ROOT ---\n";
    cout << "Root Key: " << keys[0] << endl;

    root = deleteNode(root, keys[0]);

    cout << "Root deleted using inorder successor when required.\n";

    cout << "\n--- UPDATED BST STRUCTURE ---\n";
    displayTree(root);

    cout << "\n--- INORDER AFTER DELETION ---\n";
    inorder(root);

    cout << "\n\n========================================\n";
    cout << "          TASK 2 COMPLETED\n";
    cout << "========================================\n";

    freeTree(root);

    return 0;
}









