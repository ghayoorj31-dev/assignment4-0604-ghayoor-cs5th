
#include <iostream>
#include <string>
using namespace std;

const int RR = 46;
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

class LinearProbing {
private:
    string table[TABLE_SIZE];
    int status[TABLE_SIZE]; // 0 = Empty, 1 = Occupied, 2 = Deleted
    int itemCount;
    int collisions;

    int hashFunction(string key) {
        int sum = 0;

        for (int i = 0; i < key.length(); i++) {
            sum += (int)key[i];
        }

        return (sum + RR) % TABLE_SIZE;
    }

public:
    LinearProbing() {
        itemCount = 0;
        collisions = 0;

        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = "";
            status[i] = 0;
        }
    }

    void insert(string key) {
        int index = hashFunction(key);
        int originalIndex = index;

        for (int i = 0; i < TABLE_SIZE; i++) {
            if (status[index] == 0 || status[index] == 2) {
                table[index] = key;
                status[index] = 1;
                itemCount++;

                cout << "Inserted: " << key
                     << " at index " << index << endl;
                return;
            }

            if (table[index] == key) {
                cout << "Duplicate key: " << key << endl;
                return;
            }

            collisions++;
            index = (index + 1) % TABLE_SIZE;
        }

        cout << "Hash table is full. Could not insert: "
             << key << endl;
    }

    bool search(string key) {
        int index = hashFunction(key);

        for (int i = 0; i < TABLE_SIZE; i++) {
            if (status[index] == 0) {
                return false;
            }

            if (status[index] == 1 &&
                table[index] == key) {
                return true;
            }

            index = (index + 1) % TABLE_SIZE;
        }

        return false;
    }

    void deleteKey(string key) {
        int index = hashFunction(key);

        for (int i = 0; i < TABLE_SIZE; i++) {
            if (status[index] == 0) {
                cout << "Key not found: " << key << endl;
                return;
            }

            if (status[index] == 1 &&
                table[index] == key) {
                status[index] = 2;
                table[index] = "";
                itemCount--;

                cout << "Deleted: " << key << endl;
                return;
            }

            index = (index + 1) % TABLE_SIZE;
        }

        cout << "Key not found: " << key << endl;
    }

    void display() {
        cout << "\n========== HASH TABLE ==========\n";

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";

            if (status[i] == 0) {
                cout << "EMPTY";
            }
            else if (status[i] == 2) {
                cout << "DELETED";
            }
            else {
                cout << table[i];
            }

            cout << endl;
        }
    }

    void displayStatistics() {
        cout << "Table Size: " << TABLE_SIZE << endl;
        cout << "Number of Keys: " << itemCount << endl;
        cout << "Total Collisions: " << collisions << endl;

        double loadFactor =
            (double)itemCount / TABLE_SIZE;

        cout << "Load Factor: " << loadFactor << endl;
    }
};

int main() {
    cout << "==========================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                ASSIGNMENT 4\n";
    cout << "==========================================\n";

    cout << "\nHash Table Size: " << TABLE_SIZE << endl;
    cout << "Roll Number RR: " << RR << endl;

    LinearProbing hashTable;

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

    cout << "\n========== STATISTICS ==========\n";
    hashTable.displayStatistics();

    cout << "\n========== DELETION ==========\n";

    hashTable.deleteKey("Zafar Park");

    hashTable.display();

    cout << "\n========== UPDATED STATISTICS ==========\n";
    hashTable.displayStatistics();

    cout << "\n==========================================\n";
    cout << "       LINEAR PROBING COMPLETED\n";
    cout << "==========================================\n";

    return 0;
}
