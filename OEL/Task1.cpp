#include <iostream>
using namespace std;
void heapifyDown(int arr[], int n, int i, bool isMin) {
    while (true) {
        int target = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n && ((isMin && arr[left] < arr[target]) || (!isMin && arr[left] > arr[target])))
            target = left;
        if (right < n && ((isMin && arr[right] < arr[target]) || (!isMin && arr[right] > arr[target])))
            target = right;
        if (target == i)
            break;
        int temp = arr[i];
        arr[i] = arr[target];
        arr[target] = temp;
        i = target;
    }
}
void buildHeapHeapifyDown(int arr[], int n, bool isMin) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapifyDown(arr, n, i, isMin);
}
void heapifyUp(int arr[], int i, bool isMin) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if ((isMin && arr[i] < arr[parent]) || (!isMin && arr[i] > arr[parent])) {
            int temp = arr[i];
            arr[i] = arr[parent];
            arr[parent] = temp;
            i = parent;
        } else {
            break;
        }
    }
}
void buildHeapInsertion(int arr[], int n, bool isMin) {
    int temp[1000];
    for (int i = 0; i < n; i++) {
        temp[i] = arr[i];
        heapifyUp(temp, i, isMin);
    }
    for (int i = 0; i < n; i++)
        arr[i] = temp[i];
}
int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    int arr[1000];
    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++)
        cin >> arr[i];
    int heapChoice;
    cout << "Choose heap type (1 for Min-Heap, 2 for Max-Heap): ";
    cin >> heapChoice;
    bool isMin = (heapChoice == 1);
    int methodChoice;
    cout << "Choose method (1 for Heapify-Down, 2 for Insertion): ";
    cin >> methodChoice;
    if (methodChoice == 1)
        buildHeapHeapifyDown(arr, n, isMin);
    else
        buildHeapInsertion(arr, n, isMin);
    cout << "Resulting Heap Array: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
    return 0;
}