#include <iostream>
using namespace std;
const int EMPTY = -1;
const int DELETED = -2;
const int M = 11;
bool insertKey(int table[], int key) {
    int h = key % M;
    for (int i = 0; i < M; i++) {
        int index = (h + i * i) % M;
        cout << "Visiting index " << index << endl;
        if (table[index] == EMPTY || table[index] == DELETED) {
            table[index] = key;
            return true;
        }
    }
    return false;
}
int searchKey(int table[], int key) {
    int h = key % M;
    for (int i = 0; i < M; i++) {
        int index = (h + i * i) % M;
        if (table[index] == EMPTY) return -1;
        if (table[index] == key) return index;
    }
    return -1;
}
bool deleteKey(int table[], int key) {
    int index = searchKey(table, key);
    if (index == -1) return false;
    table[index] = DELETED;
    return true;
}
void displayTable(int table[]) {
    for (int i = 0; i < M; i++) {
        cout << "Index " << i << ": ";
        if (table[i] == EMPTY) cout << "EMPTY";
        else if (table[i] == DELETED) cout << "DELETED";
        else cout << table[i];
        cout << endl;
    }
}
int main() {
    int table[M];
    for (int i = 0; i < M; i++) table[i] = EMPTY;
    int keys[] = {4, 15, 26, 37, 48, 59};
    for (int i = 0; i < 6; i++) {
        cout << "Inserting " << keys[i] << ":" << endl;
        bool ok = insertKey(table, keys[i]);
        cout << "Result: " << (ok ? "success" : "failure") << endl << endl;
    }
    cout << "Table after insertions:" << endl;
    displayTable(table);
    cout << endl << "Inserting 70:" << endl;
    bool ins70 = insertKey(table, 70);
    cout << "Expected = false, Actual = " << (ins70 ? "true" : "false") << ", "
         << (!ins70 ? "PASS" : "FAIL") << endl;
    cout << endl << "Deleting 15: ";
    bool del15 = deleteKey(table, 15);
    cout << (del15 ? "true" : "false") << endl;
    int idx59 = searchKey(table, 59);
    cout << "Search 59 after deletion: Expected = found, Actual index = " << idx59
         << ", " << (idx59 != -1 ? "PASS" : "FAIL") << endl;
    cout << endl << "Inserting 70 again:" << endl;
    bool ins70b = insertKey(table, 70);
    cout << "Expected = true, Actual = " << (ins70b ? "true" : "false") << ", "
         << (ins70b ? "PASS" : "FAIL") << endl;
    int idx81 = searchKey(table, 81);
    cout << endl << "Search missing key 81: Expected = -1, Actual = " << idx81
         << ", " << (idx81 == -1 ? "PASS" : "FAIL") << endl;
    cout << endl << "Final table:" << endl;
    displayTable(table);
    return 0;
}