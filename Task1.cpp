#include <iostream>
#include <vector>
using namespace std;
const int TABLE_SIZE = 7;
int hashFunction(int key) {
    return key % TABLE_SIZE;
}
bool insertKey(vector<vector<int>>& table, int key) {
    int index = hashFunction(key);
    table[index].push_back(key);
    return true;
}
bool searchKey(const vector<vector<int>>& table, int key) {
    int index = hashFunction(key);
    for (int i = 0; i < (int)table[index].size(); i++) {
        if (table[index][i] == key)
            return true;
    }
    return false;
}
bool removeKey(vector<vector<int>>& table, int key) {
    int index = hashFunction(key);
    for (int i = 0; i < (int)table[index].size(); i++) {
        if (table[index][i] == key) {
            table[index].erase(table[index].begin() + i);
            return true;
        }
    }
    return false;
}
void displayTable(const vector<vector<int>>& table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << "Bucket " << i << ": ";
        for (int j = 0; j < (int)table[i].size(); j++) {
            cout << table[i][j] << " ";
        }
        cout << endl;
    }
}
int countKeys(const vector<vector<int>>& table) {
    int count = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
        count += table[i].size();
    }
    return count;
}
double loadFactor(const vector<vector<int>>& table) {
    return (double)countKeys(table) / TABLE_SIZE;
}
int main() {
    vector<vector<int>> table(TABLE_SIZE);

    int keys[] = {7, 18, 25, 10, 15, 20};
    for (int i = 0; i < 6; i++) {
        insertKey(table, keys[i]);
    }
    cout << "Table after insertion:" << endl;
    displayTable(table);
    cout << endl;
    bool f25 = searchKey(table, 25);
    cout << "Search 25: Expected = true, Actual = " << (f25 ? "true" : "false")
         << ", " << (f25 ? "PASS" : "FAIL") << endl;
    bool f99 = searchKey(table, 99);
    cout << "Search 99: Expected = false, Actual = " << (f99 ? "true" : "false")
         << ", " << (!f99 ? "PASS" : "FAIL") << endl;
    cout << "Count = " << countKeys(table) << ", Load Factor = " << loadFactor(table) << endl;
    cout << endl;
    bool removed = removeKey(table, 25);
    cout << "Remove 25: Expected = true, Actual = " << (removed ? "true" : "false")
         << ", " << (removed ? "PASS" : "FAIL") << endl;
    bool f25b = searchKey(table, 25);
    cout << "Search 25 again: Expected = false, Actual = " << (f25b ? "true" : "false")
         << ", " << (!f25b ? "PASS" : "FAIL") << endl;
    bool removed99 = removeKey(table, 99);
    cout << "Remove 99: Expected = false, Actual = " << (removed99 ? "true" : "false")
         << ", " << (!removed99 ? "PASS" : "FAIL") << endl;
    cout << "Count after deletion = " << countKeys(table) << ", Load Factor = " << loadFactor(table) << endl;
    cout << endl;
   cout << "Table after deletion:" << endl;
    displayTable(table);
    return 0;
}