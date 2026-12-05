// Include the required header files
#include<iostream>
#include<fstream>
using namespace std;

// Define the pivot selection strategy
#define pivotStrategy medianElement

#if !defined(pivotStrategy) || (pivotStrategy == medianElement)
    #include<queue>
    #include<vector>
#endif

/*
Name        : selectPivot()
Description : Selects the pivot element for quickselect
Arguments   : The array, the left bound and the right bound, in that order
Return      : The pivot element
*/
int selectPivot(int arr[], int low, int high) {
    
    #if !defined(pivotStrategy) || (pivotStrategy == medianElement)
        priority_queue<int> left;
        priority_queue<int, vector<int>, greater<int>> right;
        int median = arr[low];
        
        // Loop through the array to find the median
        for(int i = low + 1; i <= high; i++) {

            // If number less than median, add it to left
            if(arr[i] < median) {
                left.push(arr[i]);
                if(i % 2 == 1) {
                    right.push(median);
                    median = (left.top() + right.top())/2;
                }
                else {
                    median = left.top();
                    left.pop();
                }
            }

            // If number greater than median, add it to right
            else {
                right.push(arr[i]);
                if(i % 2 == 1) {
                    left.push(median);
                    median = (left.top() + right.top())/2;
                }
                else {
                    median = right.top();
                    right.pop();
                }
            }
        }

        // Find the array index of the median element
        int result = low;
        for(int i = low; i <= high; i++) {
            if(arr[i] == median) {
                result = i;
                break;
            }
        }
        
        // Return the median index
        return result;
    #endif

    #if pivotStrategy == firstElement
        // Return the first element as the pivot
        return low;
    #endif

    #if pivotStrategy == lastElement
        // Return the last element as the pivot
        return high;
    #endif

    #if pivotStrategy == middleElement
        // Calculate the middle index and return the element at that index
        int mid = low + (high - low) / 2;
        return mid;
    #endif

    #if pivotStrategy == randomElement
        // Seed the random number generator and select a random index between low and high
        srand(time(0));
        int randomIndex = low + rand() % (high - low + 1);
        return randomIndex;
    #endif
}

/*
Name        : partition()
Description : Partitions the array into two subarrays by finding a pivot point
Arguments   : The array and the boundaries of subarrays, in that order
Return      : The index of the pivot partition
*/
int partition(int arr[], int low, int high) {
    
    int pivotIndex = selectPivot(arr, low, high);
    swap(arr[pivotIndex], arr[high]);
    int pivot = low - 1;

    // Traverse the subarray to find the pivot point
    for(int i = low; i < high; i++) {
        if(arr[i] < arr[high]) {
            pivot++;
            swap(arr[pivot], arr[i]);
        }
    }

    // Return the pivot element
    swap(arr[pivot + 1], arr[high]);
    return pivot + 1;
}

/*
Name        : quickSort()
Description : Sorts the array using Quick Sort recursively
Arguments   : The array to be sorted and the boundaries of the array, in that order
Return      : None
*/
void quickSort(int arr[], int low, int high) {
    
    // Handle the base case
    if(low >= high)
        return;
    
    // Partition the array by the pivot element
    int pivot = partition(arr, low, high);

    // Sort the left and right subarrays of the pivot
    quickSort(arr, low, pivot - 1);
    quickSort(arr, pivot + 1, high);

    // Return
    return;
}

/*
Name        : main()
Description : Handles I/O and calls the required subroutines
Arguments   : None
Return      : Integer 0
*/
int main() {

    // Open the input file and handle the exception
    ifstream input;
    input.open("Input.txt");
    if(input.fail()) {
        cerr << "Please provide the correct Input File...!!!" << endl;
        exit(0);
    }

    // Declare the required variables and read the input
    int n;
    input >> n;
    int *arr = new int[n];
    for(int i = 0; i < n; i++)
        input >> arr[i];

    // Close the input file
    input.close();

    // Call the subroutine to sort the array
    quickSort(arr, 0, n - 1);

    // Open the output file
    ofstream output;
    output.open("Output.txt");

    // Write the output to the output file
    for(int i = 0; i < n; i++)
        (i == 0) ? (output << arr[i]) : (output << ' ' << arr[i]);
    
    // Delete the array, close the output file and return
    delete[] arr;
    output.close();
    return 0;
}