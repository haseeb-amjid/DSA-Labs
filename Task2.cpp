#include <iostream>
using namespace std;
const int EMPTY = -1;
const int DELETED = -2;
const int M = 11;
bool insertKey(int table[], int key) {
    int h = key % M;
    for (int i = 0; i < M; i++) {
        int index = (h + i) % M;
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
        int index = (h + i) % M;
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
    int table1[M];
    for (int i = 0; i < M; i++) table1[i] = EMPTY;
    cout << "Inserting 10:" << endl;
    insertKey(table1, 10);
    cout << "Inserting 21:" << endl;
    insertKey(table1, 21);
    cout << "Inserting 32:" << endl;
    insertKey(table1, 32);
    cout << endl << "Table after insertions:" << endl;
    displayTable(table1);
    cout << endl << "Deleting 21: ";
    bool del21 = deleteKey(table1, 21);
    cout << (del21 ? "true" : "false") << endl;
    int idx32 = searchKey(table1, 32);
    cout << "Search 32 after deletion: Expected = found, Actual index = " << idx32
         << ", " << (idx32 != -1 ? "PASS" : "FAIL") << endl;
    cout << endl << "Inserting 43:" << endl;
    insertKey(table1, 43);
    cout << "Deleted slot reused, table1[0] = " << table1[0] << endl;
    int idx99 = searchKey(table1, 99);
    cout << endl << "Search 99: Expected = -1, Actual = " << idx99 << ", "
         << (idx99 == -1 ? "PASS" : "FAIL") << endl;
    cout << endl << "Final table1:" << endl;
    displayTable(table1);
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
    cout << endl << "---- Empty table test ----" << endl;
    int table3[M];
    for (int i = 0; i < M; i++) table3[i] = EMPTY;
    int idxEmptySearch = searchKey(table3, 50);
    cout << "Search 50 on empty table: Expected = -1, Actual = " << idxEmptySearch
         << ", " << (idxEmptySearch == -1 ? "PASS" : "FAIL") << endl;
    bool delEmpty = deleteKey(table3, 50);
    cout << "Delete 50 on empty table: Expected = false, Actual = " << (delEmpty ? "true" : "false")
         << ", " << (!delEmpty ? "PASS" : "FAIL") << endl;
    return 0;
}