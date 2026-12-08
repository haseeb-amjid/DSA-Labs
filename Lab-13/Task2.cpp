#include <iostream>
#include <string>
using namespace std;
struct Student
{
    string name;
    int marks;
};
void displayList(Student arr[], int n)
{
    for(int i = 0; i < n; i++)
    {
        cout << arr[i].name << " " << arr[i].marks << endl;
    }
}
void bubbleSort(Student arr[], int n, int &comparisons, int &swaps)
{
    comparisons = 0;
    swaps = 0;
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            comparisons++;
            if(arr[j].marks < arr[j + 1].marks)
            {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
            }
        }
    }
}
void selectionSort(Student arr[], int n, int &comparisons, int &swaps)
{
    comparisons = 0;
    swaps = 0;
    for(int i = 0; i < n - 1; i++)
    {
        int maxIndex = i;
        for(int j = i + 1; j < n; j++)
        {
            comparisons++;
            if(arr[j].marks > arr[maxIndex].marks)
            {
                maxIndex = j;
            }
        }
        if(maxIndex != i)
        {
            Student temp = arr[i];
            arr[i] = arr[maxIndex];
            arr[maxIndex] = temp;
            swaps++;
        }
    }
}
void insertionSort(Student arr[], int n, int &comparisons, int &swaps)
{
    comparisons = 0;
    swaps = 0;
    for(int i = 1; i < n; i++)
    {
        Student key = arr[i];
        int j = i - 1;
        while(j >= 0)
        {
            comparisons++;
            if(arr[j].marks < key.marks)
            {
                arr[j + 1] = arr[j];
                j--;
                swaps++;
            }
            else
            {
                break;
            }
        }
        arr[j + 1] = key;
    }
}
int main()
{
    int n;
    cout << "Enter number of students: ";
    cin >> n;
    Student* original = new Student[n];
    for(int i = 0; i < n; i++)
    {
        cout << "Enter name and marks of student " << i + 1 << ": ";
        cin >> original[i].name >> original[i].marks;
    }
    cout << "Original unsorted list:" << endl;
    displayList(original, n);
    Student* bubbleArr = new Student[n];
    Student* selectionArr = new Student[n];
    Student* insertionArr = new Student[n];
    for(int i = 0; i < n; i++)
    {
        bubbleArr[i] = original[i];
        selectionArr[i] = original[i];
        insertionArr[i] = original[i];
    }
    int bubbleComparisons, bubbleSwaps;
    int selectionComparisons, selectionSwaps;
    int insertionComparisons, insertionSwaps;
    bubbleSort(bubbleArr, n, bubbleComparisons, bubbleSwaps);
    selectionSort(selectionArr, n, selectionComparisons, selectionSwaps);
    insertionSort(insertionArr, n, insertionComparisons, insertionSwaps);
    cout << "Bubble Sort Result (Descending by Marks):" << endl;
    displayList(bubbleArr, n);
    cout << "Total Comparisons: " << bubbleComparisons << endl;
    cout << "Total Swaps: " << bubbleSwaps << endl;
    cout << "Selection Sort Result (Descending by Marks):" << endl;
    displayList(selectionArr, n);
    cout << "Total Comparisons: " << selectionComparisons << endl;
    cout << "Total Swaps: " << selectionSwaps << endl;
    cout << "Insertion Sort Result (Descending by Marks):" << endl;
    displayList(insertionArr, n);
    cout << "Total Comparisons: " << insertionComparisons << endl;
    cout << "Total Swaps: " << insertionSwaps << endl;
    cout << "Conclusion:" << endl;
    int minSwaps = bubbleSwaps;
    string minName = "Bubble Sort";
    if(selectionSwaps < minSwaps)
    {
        minSwaps = selectionSwaps;
        minName = "Selection Sort";
    }
    if(insertionSwaps < minSwaps)
    {
        minSwaps = insertionSwaps;
        minName = "Insertion Sort";
    }
    cout << "Algorithm with least swaps: " << minName << " (" << minSwaps << " swaps)" << endl;
    int maxComp = bubbleComparisons;
    string maxName = "Bubble Sort";
    if(selectionComparisons > maxComp)
    {
        maxComp = selectionComparisons;
        maxName = "Selection Sort";
    }
    if(insertionComparisons > maxComp)
    {
        maxComp = insertionComparisons;
        maxName = "Insertion Sort";
    }
    cout << "Algorithm with largest number of comparisons: " << maxName << " (" << maxComp << " comparisons)" << endl;
    cout << "For small N, Insertion Sort is generally preferred since it has low overhead, performs well on nearly sorted data, and is simple to implement." << endl;
    delete[] original;
    delete[] bubbleArr;
    delete[] selectionArr;
    delete[] insertionArr;
    return 0;
}