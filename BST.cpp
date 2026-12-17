
#include <iostream>
#include <ctime>
#include <iomanip>
using namespace std;

// ==========================================
// BINARY SEARCH TREE NODE
// ==========================================

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = NULL;
        right = NULL;
    }
};

// ==========================================
// BINARY SEARCH TREE CLASS
// ==========================================

class BinarySearchTree {
private:
    Node* root;

    // Insert a new node
    Node* insertNode(Node* node, int value) {
        if (node == NULL) {
            return new Node(value);
        }

        if (value < node->data) {
            node->left = insertNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = insertNode(node->right, value);
        }

        return node;
    }

    // Search for a value
    bool searchNode(Node* node, int value) {
        if (node == NULL) {
            return false;
        }

        if (node->data == value) {
            return true;
        }

        if (value < node->data) {
            return searchNode(node->left, value);
        }

        return searchNode(node->right, value);
    }

    // Inorder traversal
    void inorder(Node* node) {
        if (node != NULL) {
            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }
    }

    // Preorder traversal
    void preorder(Node* node) {
        if (node != NULL) {
            cout << node->data << " ";
            preorder(node->left);
            preorder(node->right);
        }
    }

    // Postorder traversal
    void postorder(Node* node) {
        if (node != NULL) {
            postorder(node->left);
            postorder(node->right);
            cout << node->data << " ";
        }
    }

    // Find smallest value
    Node* findMinimum(Node* node) {
        while (node != NULL && node->left != NULL) {
            node = node->left;
        }

        return node;
    }

    // Find largest value
    Node* findMaximum(Node* node) {
        while (node != NULL && node->right != NULL) {
            node = node->right;
        }

        return node;
    }

    // Delete a node using inorder successor
    Node* deleteNode(Node* node, int value) {
        if (node == NULL) {
            return NULL;
        }

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        }
        else {

            // Case 1: No left child
            if (node->left == NULL) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            // Case 2: No right child
            if (node->right == NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Case 3: Two children
            // Use inorder successor
            Node* successor = findMinimum(node->right);

            node->data = successor->data;

            node->right = deleteNode(
                node->right,
                successor->data
            );
        }

        return node;
    }

    // Calculate height in edges
    int calculateHeight(Node* node) {
        if (node == NULL) {
            return -1;
        }

        int leftHeight = calculateHeight(node->left);
        int rightHeight = calculateHeight(node->right);

        if (leftHeight > rightHeight) {
            return leftHeight + 1;
        }

        return rightHeight + 1;
    }

    // Display tree sideways
    void displayTree(Node* node, int space) {
        if (node == NULL) {
            return;
        }

        space += 7;

        displayTree(node->right, space);

        cout << endl;

        for (int i = 7; i < space; i++) {
            cout << " ";
        }

        cout << node->data << endl;

        displayTree(node->left, space);
    }

    // Free allocated memory
    void destroyTree(Node* node) {
        if (node != NULL) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

public:
    BinarySearchTree() {
        root = NULL;
    }

    void insert(int value) {
        root = insertNode(root, value);
        cout << "Inserted: " << value << endl;
    }

    void search(int value) {
        if (searchNode(root, value)) {
            cout << value << " found in the BST." << endl;
        }
        else {
            cout << value << " not found in the BST." << endl;
        }
    }

    void displayInorder() {
        cout << "Inorder: ";
        inorder(root);
        cout << endl;
    }

    void displayPreorder() {
        cout << "Preorder: ";
        preorder(root);
        cout << endl;
    }

    void displayPostorder() {
        cout << "Postorder: ";
        postorder(root);
        cout << endl;
    }

    void displayMinimum() {
        Node* minimum = findMinimum(root);

        if (minimum != NULL) {
            cout << "Smallest Value: "
                 << minimum->data << endl;
        }
    }

    void displayMaximum() {
        Node* maximum = findMaximum(root);

        if (maximum != NULL) {
            cout << "Largest Value: "
                 << maximum->data << endl;
        }
    }

    void displayHeight() {
        cout << "Tree Height (Edges): "
             << calculateHeight(root) << endl;
    }

    void display() {
        cout << "\nBST Structure (Sideways):" << endl;
        displayTree(root, 0);
        cout << endl;
    }

    void remove(int value) {
        if (!searchNode(root, value)) {
            cout << value << " not found. Cannot delete."
                 << endl;
            return;
        }

        root = deleteNode(root, value);

        cout << value << " deleted successfully."
             << endl;
    }

    ~BinarySearchTree() {
        destroyTree(root);
    }
};

// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {

    time_t now = time(0);
    tm* localTime = localtime(&now);

    cout << "==========================================" << endl;
    cout << "       DATA STRUCTURES AND ALGORITHMS" << endl;
    cout << "                ASSIGNMENT 4" << endl;
    cout << "==========================================" << endl;

    cout << "Student Name : MuhammadGhayoor" << endl;
    cout << "Roll Number  : F24-0604" << endl;
    cout << "Section      : C" << endl;

    cout << "Date         : "
         << put_time(localTime, "%d-%m-%Y") << endl;

    cout << "Time         : "
         << put_time(localTime, "%H:%M:%S") << endl;

    cout << "==========================================" << endl;

    BinarySearchTree bst;

    // Required keys for roll number F24-0946
    int keys[10] = {
        46, 59, 72, 85, 98,
        11, 24, 37, 50, 63
    };

    // Insert all required keys
    cout << "\n========== BST INSERTION ==========" << endl;

    for (int i = 0; i < 10; i++) {
        bst.insert(keys[i]);
    }

    // Display original BST
    cout << "\n========== ORIGINAL BST ==========" << endl;
    bst.display();

    // Traversal operations
    cout << "\n========== TREE TRAVERSALS ==========" << endl;

    bst.displayInorder();
    bst.displayPreorder();
    bst.displayPostorder();

    // Search key_5
    int key5 = (46 + 13 * 5) % 100;

    cout << "\n========== SEARCH OPERATION ==========" << endl;
    cout << "Searching for key_5: " << key5 << endl;

    bst.search(key5);

    // Find smallest and largest
    cout << "\n========== MINIMUM AND MAXIMUM =========="
         << endl;

    bst.displayMinimum();
    bst.displayMaximum();

    // Calculate height
    cout << "\n========== TREE HEIGHT ==========" << endl;
    bst.displayHeight();

    // Delete root key_0
    int key0 = (46 + 13 * 0) % 100;

    cout << "\n========== ROOT DELETION ==========" << endl;
    cout << "Deleting root key_0: " << key0 << endl;

    bst.remove(key0);

    // Display updated BST
    cout << "\n========== UPDATED BST ==========" << endl;
    bst.display();

    cout << "\n========== UPDATED TRAVERSALS =========="
         << endl;

    bst.displayInorder();
    bst.displayPreorder();
    bst.displayPostorder();

    cout << "\n========== UPDATED TREE HEIGHT =========="
         << endl;

    bst.displayHeight();

    cout << "\n==========================================" << endl;
    cout << "       BST PRACTICAL COMPLETED" << endl;
    cout << "==========================================" << endl;

    return 0;
}
