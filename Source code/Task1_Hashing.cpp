#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
using namespace std;

const int SIZE = 15;
const int TOTAL = 10;
const int RR = 9;

struct Node {
    string key;
    Node* next;
};

string places[TOTAL] = {
    "Home of Abdullah Sakhawat",
    "Main Chowk",
    "Ibne Seena Hospital",
    "Dawn Public School",
    "Markazi Jamia Masjid",
    "Government Graveyard KTS",
    "Akhter Nawaz Khan Shaheed Cricket Stadium",
    "Public Library Khalabat",
    "Government Girls Degree College",
    "Government High School Sector 3"
};

int asciiSum(string key) {
    int sum = 0;
    for (int i = 0; i < key.length(); i++)
        sum += (int)key[i];
    return sum;
}

int hashFunction(string key) {
    return (asciiSum(key) + RR) % SIZE;
}

void displayChaining(Node* table[]) {
    cout << "\n--- SEPARATE CHAINING TABLE ---\n";

    for (int i = 0; i < SIZE; i++) {
        cout << i << ": ";
        Node* current = table[i];

        while (current != NULL) {
            cout << "[" << current->key << "] -> ";
            current = current->next;
        }

        cout << "NULL\n";
    }
}

void insertChaining(Node* table[], string key) {
    int index = hashFunction(key);
    Node* newNode = new Node;
    newNode->key = key;
    newNode->next = NULL;

    if (table[index] == NULL) {
        table[index] = newNode;
    } else {
        cout << "Collision at index " << index
             << " while inserting " << key << endl;

        Node* current = table[index];
        while (current->next != NULL)
            current = current->next;

        current->next = newNode;
    }
}

bool searchChaining(Node* table[], string key) {
    int index = hashFunction(key);
    Node* current = table[index];

    while (current != NULL) {
        if (current->key == key)
            return true;
        current = current->next;
    }

    return false;
}

bool deleteChaining(Node* table[], string key) {
    int index = hashFunction(key);
    Node* current = table[index];
    Node* previous = NULL;

    while (current != NULL) {
        if (current->key == key) {
            if (previous == NULL)
                table[index] = current->next;
            else
                previous->next = current->next;

            delete current;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

void insertLinear(string table[], string key, int &collisions) {
    int index = hashFunction(key);
    int originalIndex = index;

    while (table[index] != "") {
        cout << "Collision at index " << index
             << " while inserting " << key << endl;

        collisions++;
        index = (index + 1) % SIZE;

        if (index == originalIndex) {
            cout << "Hash table is full!\n";
            return;
        }
    }

    table[index] = key;

    cout << "Inserted: " << key
         << " | Hash index: " << originalIndex
         << " | Final position: " << index << endl;
}

void displayLinear(string table[]) {
    cout << "\n--- LINEAR PROBING TABLE ---\n";

    for (int i = 0; i < SIZE; i++) {
        cout << i << ": ";

        if (table[i] == "")
            cout << "EMPTY";
        else
            cout << table[i];

        cout << endl;
    }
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
    cout << "Assignment: Hashing Implementation\n";
    cout << "Date and Time: " << asctime(localTime);
    cout << "========================================\n";

    cout << "\nHASH TABLE PARAMETERS\n";
    cout << "RR = 9\n";
    cout << "Table Size = 15\n";
    cout << "Hash Function = (ASCII Sum + 9) % 15\n";

    cout << "\n--- KEY HASH CALCULATIONS ---\n";

    for (int i = 0; i < TOTAL; i++) {
        cout << places[i]
             << " | ASCII Sum: " << asciiSum(places[i])
             << " | Hash Index: " << hashFunction(places[i])
             << endl;
    }

    // PART 1: SEPARATE CHAINING

    cout << "\n========================================\n";
    cout << "       PART 1: SEPARATE CHAINING\n";
    cout << "========================================\n";

    Node* chainingTable[SIZE] = {NULL};

    for (int i = 0; i < TOTAL; i++)
        insertChaining(chainingTable, places[i]);

    displayChaining(chainingTable);

    cout << "\nSearching for existing key: Main Chowk\n";

    if (searchChaining(chainingTable, "Main Chowk"))
        cout << "Main Chowk found successfully.\n";
    else
        cout << "Main Chowk not found.\n";

    cout << "\nSearching for missing key: Unknown Place\n";

    if (searchChaining(chainingTable, "Unknown Place"))
        cout << "Unknown Place found.\n";
    else
        cout << "Unknown Place not found.\n";

    cout << "\nDeleting: Main Chowk\n";

    if (deleteChaining(chainingTable, "Main Chowk"))
        cout << "Main Chowk deleted successfully.\n";
    else
        cout << "Key not found for deletion.\n";

    displayChaining(chainingTable);

    cout << "\nStored keys after deletion: 9\n";
    cout << "Load Factor after deletion: "
         << fixed << setprecision(2)
         << (9.0 / SIZE) << endl;

    // PART 2: LINEAR PROBING

    cout << "\n========================================\n";
    cout << "       PART 2: LINEAR PROBING\n";
    cout << "========================================\n";

    string linearTable[SIZE];
    int collisions = 0;

    for (int i = 0; i < SIZE; i++)
        linearTable[i] = "";

    for (int i = 0; i < TOTAL; i++)
        insertLinear(linearTable, places[i], collisions);

    displayLinear(linearTable);

    cout << "\nTotal collisions in Linear Probing: "
         << collisions << endl;

    cout << "\n--- METHOD COMPARISON ---\n";
    cout << "Separate chaining stores colliding keys in linked lists.\n";
    cout << "Linear probing searches for the next empty table position.\n";
    cout << "Chaining can store multiple keys at the same index.\n";
    cout << "Linear probing uses empty positions within the same array.\n";

    // Free allocated linked-list memory

    for (int i = 0; i < SIZE; i++) {
        Node* current = chainingTable[i];

        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }

    cout << "\n========================================\n";
    cout << "          TASK 1 COMPLETED\n";
    cout << "========================================\n";

    return 0;
}









