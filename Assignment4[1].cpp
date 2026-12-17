
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const int TABLE_SIZE = 12;
const int RR = 06;

string locations[10] = {
    "Home of muhammad ghayoor",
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

// ==========================================
// PART 1: SEPARATE CHAINING
// ==========================================

struct Node {
    string key;
    Node* next;

    Node(string value) {
        key = value;
        next = NULL;
    }
};

class ChainingHashTable {
private:
    Node* table[TABLE_SIZE];
    int count;

    int hashFunction(string key) {
        int sum = 0;

        for (int i = 0; i < key.length(); i++) {
            sum += (int)key[i];
        }

        return (sum + RR) % TABLE_SIZE;
    }

public:
    ChainingHashTable() {
        count = 0;

        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = NULL;
        }
    }

    void insert(string key) {
        int index = hashFunction(key);

        Node* newNode = new Node(key);
        newNode->next = table[index];
        table[index] = newNode;

        count++;

        cout << "Inserted: " << key
             << " | Index: " << index << endl;
    }

    bool search(string key) {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != NULL) {
            if (current->key == key) {
                cout << key << " found at index "
                     << index << endl;
                return true;
            }

            current = current->next;
        }

        cout << key << " not found." << endl;
        return false;
    }

    void remove(string key) {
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
                count--;

                cout << key << " deleted successfully."
                     << endl;
                return;
            }

            previous = current;
            current = current->next;
        }

        cout << key << " not found. Cannot delete."
             << endl;
    }

    void display() {
        cout << "\n========== SEPARATE CHAINING TABLE =========="
             << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";

            Node* current = table[i];

            while (current != NULL) {
                cout << current->key << " -> ";
                current = current->next;
            }

            cout << "NULL" << endl;
        }
    }

    double loadFactor() {
        return (double)count / TABLE_SIZE;
    }

    ~ChainingHashTable() {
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

// ==========================================
// PART 2: LINEAR PROBING
// ==========================================

class LinearProbingHashTable {
private:
    string table[TABLE_SIZE];

    // 0 = Empty, 1 = Occupied, 2 = Deleted
    int status[TABLE_SIZE];

    int collisions;
    int count;

    int hashFunction(string key) {
        int sum = 0;

        for (int i = 0; i < key.length(); i++) {
            sum += (int)key[i];
        }

        return (sum + RR) % TABLE_SIZE;
    }

public:
    LinearProbingHashTable() {
        collisions = 0;
        count = 0;

        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = "";
            status[i] = 0;
        }
    }

    void insert(string key) {
        int originalIndex = hashFunction(key);
        int index = originalIndex;
        int checked = 0;

        while (status[index] == 1 && checked < TABLE_SIZE) {
            collisions++;
            index = (index + 1) % TABLE_SIZE;
            checked++;
        }

        if (checked == TABLE_SIZE) {
            cout << "Table is full. Cannot insert "
                 << key << endl;
            return;
        }

        table[index] = key;
        status[index] = 1;
        count++;

        cout << "Inserted: " << key
             << " | Hash Index: " << originalIndex
             << " | Final Position: " << index << endl;
    }

    bool search(string key) {
        int index = hashFunction(key);
        int checked = 0;

        while (status[index] != 0 && checked < TABLE_SIZE) {

            if (status[index] == 1 && table[index] == key) {
                cout << key << " found at index "
                     << index << endl;
                return true;
            }

            index = (index + 1) % TABLE_SIZE;
            checked++;
        }

        cout << key << " not found." << endl;
        return false;
    }

    void remove(string key) {
        int index = hashFunction(key);
        int checked = 0;

        while (status[index] != 0 && checked < TABLE_SIZE) {

            if (status[index] == 1 && table[index] == key) {
                table[index] = "";
                status[index] = 2;
                count--;

                cout << key << " deleted from index "
                     << index << endl;
                return;
            }

            index = (index + 1) % TABLE_SIZE;
            checked++;
        }

        cout << key << " not found. Cannot delete."
             << endl;
    }

    void display() {
        cout << "\n========== LINEAR PROBING TABLE =========="
             << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";

            if (status[i] == 1) {
                cout << table[i];
            }
            else if (status[i] == 2) {
                cout << "DELETED";
            }
            else {
                cout << "EMPTY";
            }

            cout << endl;
        }
    }

    int getCollisions() {
        return collisions;
    }

    double loadFactor() {
        return (double)count / TABLE_SIZE;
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

    cout << "Student Name : Uzair Khan" << endl;
    cout << "Roll Number  : F24-0946" << endl;
    cout << "Section      : A" << endl;

    cout << "Date         : "
         << put_time(localTime, "%d-%m-%Y") << endl;

    cout << "Time         : "
         << put_time(localTime, "%H:%M:%S") << endl;

    cout << "==========================================" << endl;

    // --------------------------------------
    // SEPARATE CHAINING OPERATIONS
    // --------------------------------------

    cout << "\n\n========== PRACTICAL 1: SEPARATE CHAINING =========="
         << endl;

    ChainingHashTable chaining;

    cout << "\n========== INSERTION ==========" << endl;

    for (int i = 0; i < 10; i++) {
        chaining.insert(locations[i]);
    }

    chaining.display();

    cout << "\n========== SEARCH OPERATIONS =========="
         << endl;

    chaining.search("University of Haripur");
    chaining.search("Haripur Museum");

    cout << "\nInitial Load Factor: "
         << chaining.loadFactor() << endl;

    cout << "\n========== DELETION ==========" << endl;

    chaining.remove("Zafar Park");

    chaining.display();

    cout << "Updated Load Factor: "
         << chaining.loadFactor() << endl;

    // --------------------------------------
    // LINEAR PROBING OPERATIONS
    // --------------------------------------

    cout << "\n\n========== PRACTICAL 2: LINEAR PROBING =========="
         << endl;

    LinearProbingHashTable linear;

    cout << "\n========== INSERTION ==========" << endl;

    for (int i = 0; i < 10; i++) {
        linear.insert(locations[i]);
    }

    linear.display();

    cout << "\nTotal Collisions: "
         << linear.getCollisions() << endl;

    cout << "\n========== SEARCH OPERATIONS =========="
         << endl;

    linear.search("University of Haripur");
    linear.search("Haripur Museum");

    cout << "\n========== DELETION ==========" << endl;

    linear.remove("Zafar Park");

    linear.display();

    cout << "\nUpdated Linear Probing Load Factor: "
         << linear.loadFactor() << endl;

    cout << "\nTotal Collisions: "
         << linear.getCollisions() << endl;

    cout << "\n==========================================" << endl;
    cout << "       HASHING PRACTICALS COMPLETED" << endl;
    cout << "==========================================" << endl;

    return 0;
}
