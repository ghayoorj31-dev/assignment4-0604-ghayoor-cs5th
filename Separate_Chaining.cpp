
#include <iostream>
#include <string>
using namespace std;

const int RR = 04;
const int TABLE_SIZE = 11 + (RR % 5);
const int TOTAL_KEYS = 10;

string locations[TOTAL_KEYS] = {
    "Home of MuhammadGhayoor",
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Harkishan Garh Fort",
    "Zafar Park",
    "Italian Mall",
    "Citi Shopper Super Mall",
    "Allama Iqbal Hospital",
    "Women and Children Hospital",
    "Wonderland Park Ali Khan"
};

// Linked list node
struct Node {
    string key;
    Node* next;

    Node(string value) {
        key = value;
        next = NULL;
    }
};

class SeparateChaining {
private:
    Node* table[TABLE_SIZE];
    int itemCount;

    int hashFunction(string key) {
        int sum = 0;

        for (int i = 0; i < key.length(); i++) {
            sum += (int)key[i];
        }

        return (sum + RR) % TABLE_SIZE;
    }

public:
    SeparateChaining() {
        itemCount = 0;

        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = NULL;
        }
    }

    void insert(string key) {
        int index = hashFunction(key);

        Node* newNode = new Node(key);
        newNode->next = table[index];
        table[index] = newNode;

        itemCount++;

        cout << "Inserted: " << key
             << " at index " << index << endl;
    }

    bool search(string key) {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != NULL) {
            if (current->key == key) {
                return true;
            }

            current = current->next;
        }

        return false;
    }

    void deleteKey(string key) {
        int index = hashFunction(key);

        Node* current = table[index];
        Node* previous = NULL;

        while (current != NULL) {
            if (current->key == key) {
                if (previous == NULL) {
                    table[index] = current->next;
                }
                else {
                    previous->next = current->next;
                }

                delete current;
                itemCount--;

                cout << "Deleted: " << key << endl;
                return;
            }

            previous = current;
            current = current->next;
        }

        cout << "Key not found: " << key << endl;
    }

    void display() {
        cout << "\n========== HASH TABLE ==========\n";

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";

            Node* current = table[i];

            if (current == NULL) {
                cout << "EMPTY";
            }

            while (current != NULL) {
                cout << current->key;

                if (current->next != NULL) {
                    cout << " -> ";
                }

                current = current->next;
            }

            cout << endl;
        }
    }

    void displayLoadFactor() {
        double loadFactor =
            (double)itemCount / TABLE_SIZE;

        cout << "Number of keys: " << itemCount << endl;
        cout << "Table size: " << TABLE_SIZE << endl;
        cout << "Load Factor: " << loadFactor << endl;
    }

    ~SeparateChaining() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Node* current = table[i];

            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};

int main() {
    cout << "==========================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                ASSIGNMENT 4\n";
    cout << "==========================================\n";

    cout << "\nHash Table Size: " << TABLE_SIZE << endl;
    cout << "Roll Number RR: " << RR << endl;

    SeparateChaining hashTable;

    cout << "\n========== INSERTION ==========\n";

    for (int i = 0; i < TOTAL_KEYS; i++) {
        hashTable.insert(locations[i]);
    }

    hashTable.display();

    cout << "\n========== SEARCHING ==========\n";

    string searchKey = "University of Haripur";

    if (hashTable.search(searchKey)) {
        cout << searchKey << " found in hash table.\n";
    }
    else {
        cout << searchKey << " not found in hash table.\n";
    }

    string missingKey = "Haripur Museum";

    if (hashTable.search(missingKey)) {
        cout << missingKey << " found in hash table.\n";
    }
    else {
        cout << missingKey << " not found in hash table.\n";
    }

    cout << "\n========== LOAD FACTOR ==========\n";
    hashTable.displayLoadFactor();

    cout << "\n========== DELETION ==========\n";

    hashTable.deleteKey("Zafar Park");

    hashTable.display();

    cout << "\n========== UPDATED LOAD FACTOR ==========\n";
    hashTable.displayLoadFactor();

    cout << "\n==========================================\n";
    cout << "       SEPARATE CHAINING COMPLETED\n";
    cout << "==========================================\n";

    return 0;
}
