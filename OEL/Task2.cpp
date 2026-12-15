#include <iostream>
using namespace std;
int main() {
    int rows, cols;
    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> cols;
    int arr[100][100];
    cout << "Enter the elements of the array:" << endl;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            cin >> arr[i][j];
    int rowIndex;
    cout << "Enter the row index to sort by: ";
    cin >> rowIndex;
    int order;
    cout << "Choose sorting order (1 for Ascending, 2 for Descending): ";
    cin >> order;
    for (int i = 0; i < cols - 1; i++) {
        for (int j = 0; j < cols - 1 - i; j++) {
            bool shouldSwap;
            if (order == 1)
                shouldSwap = arr[rowIndex][j] > arr[rowIndex][j + 1];
            else
                shouldSwap = arr[rowIndex][j] < arr[rowIndex][j + 1];
            if (shouldSwap) {
                for (int k = 0; k < rows; k++) {
                    int temp = arr[k][j];
                    arr[k][j] = arr[k][j + 1];
                    arr[k][j + 1] = temp;
                }
            }
        }
    }
    cout << "Sorted Array:" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << arr[i][j] << " ";
        cout << endl;
    }
    return 0;
}