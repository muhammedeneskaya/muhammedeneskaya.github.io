
/************************************************************
 CMP2003 - Data Structures
 LAB 8 - Searching and Hashing
 ------------------------------------------------------------
 THIS IS THE ONLY FILE YOU EDIT AND SUBMIT.

 Build & run (no other files needed):
     make run
 or  g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main
************************************************************/
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

// ##########################################################
//  PART A - SEARCHING
// ##########################################################

// ----------------------------------------------------------
// Q1 - Sequential (linear) search  (10 pts)          O(n)
// ----------------------------------------------------------
int seqSearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;

    for (int i = 0; i < length; i++) {
        comparisons++;

        if (list[i] == item) {
            return i;
        }
    }

    return -1;
}

// ----------------------------------------------------------
// Q2 - Binary search  (15 pts)                     O(log n)
// ----------------------------------------------------------
int binarySearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;

    int first = 0;
    int last = length - 1;

    while (first <= last) {
        int mid = first + (last - first) / 2;

        comparisons++;

        if (list[mid] == item) {
            return mid;
        }
        else if (list[mid] > item) {
            last = mid - 1;
        }
        else {
            first = mid + 1;
        }
    }

    return -1;
}

// ----------------------------------------------------------
// Q3 - Interpolation search  (15 pts)
// ----------------------------------------------------------
int interpolationSearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;

    if (length <= 0) {
        return -1;
    }

    int low = 0;
    int high = length - 1;

    while (low <= high && item >= list[low] && item <= list[high]) {

        int pos;

        if (list[low] == list[high]) {
            pos = low;
        }
        else {
            pos = low + (int)(((long long)(item - list[low]) * (high - low))
                              / (list[high] - list[low]));
        }

        comparisons++;

        if (list[pos] == item) {
            return pos;
        }
        else if (list[pos] < item) {
            low = pos + 1;
        }
        else {
            high = pos - 1;
        }
    }

    return -1;
}


// ##########################################################
//  PART B - HASHING
// ##########################################################

const int EMPTY = -1;

// ==========================================================
//  hashTable - linear probing
// ==========================================================
class hashTable {
public:
    hashTable(int size = 13);
    ~hashTable();
    hashTable(const hashTable&) = delete;
    hashTable& operator=(const hashTable&) = delete;

    int hashFunction(int key) const { return key % HTSize; }
    int size() const { return length; }
    bool isFull() const { return length == HTSize; }
    void print() const;

    void insert(int key); 
    int search(int key) const;

protected:
    int HTSize;
    int length;
    int* table;
};

// ---------- given ----------
hashTable::hashTable(int size) {
    HTSize = (size > 0) ? size : 13;
    length = 0;
    table = new int[HTSize];

    for (int i = 0; i < HTSize; i++)
        table[i] = EMPTY;
}

hashTable::~hashTable() {
    delete[] table;
}

void hashTable::print() const {
    for (int i = 0; i < HTSize; i++) {
        cout << "[" << i << "] ";

        if (table[i] == EMPTY)
            cout << "-";
        else
            cout << table[i];

        cout << "   ";
    }

    cout << endl;
}

// ----------------------------------------------------------
// Q4 - insert with linear probing  (20 pts)
// ----------------------------------------------------------
void hashTable::insert(int key) {

    if (isFull()) {
        cerr << "Hash table is full. Cannot insert key." << endl;
        return;
    }

    int index = hashFunction(key);
    int start = index;

    while (table[index] != EMPTY) {

        if (table[index] == key) {
            cerr << "Duplicate key. Cannot insert." << endl;
            return;
        }

        index = (index + 1) % HTSize;

        if (index == start) {
            cerr << "Hash table is full. Cannot insert key." << endl;
            return;
        }
    }

    table[index] = key;
    length++;
}

// ----------------------------------------------------------
// Q5 - search with linear probing  (15 pts)
// ----------------------------------------------------------
int hashTable::search(int key) const {

    int index = hashFunction(key);

    for (int i = 0; i < HTSize; i++) {

        if (table[index] == EMPTY) {
            return -1;
        }

        if (table[index] == key) {
            return index;
        }

        index = (index + 1) % HTSize;
    }

    return -1;
}

// ==========================================================
//  chainHashTable - chaining
// ==========================================================
struct nodeType {
    int info;
    nodeType* link;
};

class chainHashTable {
public:
    chainHashTable(int size = 7);
    ~chainHashTable();
    chainHashTable(const chainHashTable&) = delete;
    chainHashTable& operator=(const chainHashTable&) = delete;

    int hashFunction(int key) const { return key % HTSize; }
    int size() const { return length; }
    void print() const;

    void insert(int key);
    bool search(int key) const;

protected:
    int HTSize;
    int length;
    nodeType** table;
};

// ---------- given ----------
chainHashTable::chainHashTable(int size) {
    HTSize = (size > 0) ? size : 7;
    length = 0;
    table = new nodeType*[HTSize];

    for (int i = 0; i < HTSize; i++)
        table[i] = nullptr;
}

chainHashTable::~chainHashTable() {
    for (int i = 0; i < HTSize; i++) {
        nodeType* current = table[i];

        while (current != nullptr) {
            nodeType* temp = current;
            current = current->link;
            delete temp;
        }
    }

    delete[] table;
}

void chainHashTable::print() const {
    for (int i = 0; i < HTSize; i++) {
        cout << "[" << i << "]: ";

        for (nodeType* p = table[i]; p != nullptr; p = p->link)
            cout << p->info << " -> ";

        cout << "nullptr" << endl;
    }
}

// ----------------------------------------------------------
// Q6 - insert with chaining  (15 pts)
// ----------------------------------------------------------
void chainHashTable::insert(int key) {

    int index = hashFunction(key);

    nodeType* current = table[index];

    while (current != nullptr) {

        if (current->info == key) {
            cerr << "Duplicate key. Cannot insert." << endl;
            return;
        }

        current = current->link;
    }

    nodeType* newNode = new nodeType;

    newNode->info = key;
    newNode->link = table[index];

    table[index] = newNode;

    length++;
}

// ----------------------------------------------------------
// Q7 - search with chaining  (10 pts)
// ----------------------------------------------------------
bool chainHashTable::search(int key) const {

    int index = hashFunction(key);

    nodeType* current = table[index];

    while (current != nullptr) {

        if (current->info == key) {
            return true;
        }

        current = current->link;
    }

    return false;
}


// ==========================================================
// EXAMPLE MAIN
// ==========================================================
#ifndef AUTOGRADING
int main() {

    cout << "=== Q1-Q3: searching a sorted list of 1000 numbers ===" << endl;

    const int N = 1000;
    int list[N];

    for (int i = 0; i < N; i++)
        list[i] = 3 * i;

    int targets[] = { 2997, 1500, 1501 };

    for (int item : targets) {

        cout << "search " << item << ":" << endl;

        int c = 0;

        int idx = seqSearch(list, N, item, c);
        cout << "  sequential    -> index " << idx
             << ", " << c << " comparisons" << endl;

        idx = binarySearch(list, N, item, c);
        cout << "  binary        -> index " << idx
             << ", " << c << " comparisons" << endl;

        idx = interpolationSearch(list, N, item, c);
        cout << "  interpolation -> index " << idx
             << ", " << c << " comparisons" << endl;
    }

    cout << "\n=== Q4-Q5: linear probing (HTSize = 13) ===" << endl;

    hashTable ht(13);

    int keys[] = { 18, 41, 22, 44, 59, 32, 31, 73 };

    for (int k : keys) {
        ht.insert(k);
        cout << "insert " << k
             << " (hash " << ht.hashFunction(k) << ")" << endl;
    }

    ht.print();

    cout << "search 31 -> index " << ht.search(31) << endl;
    cout << "search 99 -> index " << ht.search(99) << endl;

    cout << "\n=== Q6-Q7: chaining (HTSize = 7) ===" << endl;

    chainHashTable ch(7);

    int chainKeys[] = { 50, 700, 76, 85, 92, 73, 101 };

    for (int k : chainKeys)
        ch.insert(k);

    ch.print();

    cout << "search 85 -> "
         << (ch.search(85) ? "true" : "false") << endl;

    cout << "search 99 -> "
         << (ch.search(99) ? "true" : "false") << endl;

    cout << "\n=== DONE ===" << endl;

    return 0;
}
#endif
