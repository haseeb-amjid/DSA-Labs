#include <iostream>
using namespace std;
const int EMPTY = -1;
const int DELETED = -2;
const int M = 11;
int hash1(int key) { return key % M; }
int hash2(int key) { return 7 - (key % 7); }
bool insertKey(int table[], int key) {
    int h1 = hash1(key);
    int h2 = hash2(key);
    for (int i = 0; i < M; i++) {
        int index = (h1 + i * h2) % M;
        cout << "Visiting index " << index << endl;
        if (table[index] == EMPTY || table[index] == DELETED) {
            table[index] = key;
            return true;
        }
    }
    return false;
}
int searchKey(int table[], int key) {
    int h1 = hash1(key);
    int h2 = hash2(key);
    for (int i = 0; i < M; i++) {
        int index = (h1 + i * h2) % M;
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
    int keys[] = {4, 15, 26, 37, 48, 59, 70};
    for (int i = 0; i < 7; i++) {
        int key = keys[i];
        cout << "Inserting " << key << " (h1=" << hash1(key) << ", h2=" << hash2(key) << "):" << endl;
        bool ok = insertKey(table, key);
        cout << "Result: " << (ok ? "success" : "failure") << endl << endl;
    }
    cout << "Table after insertions:" << endl;
    displayTable(table);
    int idx59 = searchKey(table, 59);
    cout << endl << "Search 59: Expected = found, Actual index = " << idx59
         << ", " << (idx59 != -1 ? "PASS" : "FAIL") << endl;
    int idx100 = searchKey(table, 100);
    cout << "Search missing key 100: Expected = -1, Actual = " << idx100
         << ", " << (idx100 == -1 ? "PASS" : "FAIL") << endl;
    cout << endl << "Deleting 4: ";
    bool del4 = deleteKey(table, 4);
    cout << (del4 ? "true" : "false") << endl;
    int idx4again = searchKey(table, 4);
    cout << "Search 4 again: Expected = -1, Actual = " << idx4again
         << ", " << (idx4again == -1 ? "PASS" : "FAIL") << endl;
    int idx59b = searchKey(table, 59);
    cout << "Search 59 (passes through the deleted slot): Expected = found, Actual index = "
         << idx59b << ", " << (idx59b != -1 ? "PASS" : "FAIL") << endl;
    cout << endl << "---- Full table test ----" << endl;
    int table2[M];
    for (int i = 0; i < M; i++) table2[i] = EMPTY;
    for (int i = 0; i <= 10; i++) insertKey(table2, i);
    cout << endl << "Table2 after filling:" << endl;
    displayTable(table2);
    cout << endl << "Insert 11 into full table: ";
    bool ins11 = insertKey(table2, 11);
    cout << "Expected = false, Actual = " << (ins11 ? "true" : "false") << ", "
         << (!ins11 ? "PASS" : "FAIL") << endl;
    cout << endl << "Delete key 5: " << (deleteKey(table2, 5) ? "true" : "false") << endl;
    cout << "Insert 11 again: ";
    bool ins11b = insertKey(table2, 11);
    cout << "Expected = true, Actual = " << (ins11b ? "true" : "false") << ", "
         << (ins11b ? "PASS" : "FAIL") << endl;
    return 0;
}