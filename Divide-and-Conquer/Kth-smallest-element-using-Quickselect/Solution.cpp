// Include the required header files
#include<iostream>
#include<fstream>
#include<array>
using namespace std;

// Define the pivot selection strategy
#define pivotStrategy medianElement

#if !defined(pivotStrategy) || (pivotStrategy == medianElement)
    #include<vector>
    #include<queue>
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
        int result = arr[low];
        
        // Loop through the array to find the median
        for(int i = low + 1; i <= high; i++) {

            // If number less than median, add it to left
            if(arr[i] < result) {
                left.push(arr[i]);
                if(i % 2 == 1) {
                    right.push(result);
                    result = (left.top() + right.top())/2;
                }
                else {
                    result = left.top();
                    left.pop();
                }
            }

            // If number greater than median, add it to right
            else {
                right.push(arr[i]);
                if(i % 2 == 1) {
                    left.push(result);
                    result = (left.top() + right.top())/2;
                }
                else {
                    result = right.top();
                    right.pop();
                }
            }
        }

        // Return the result
        return result;
    #endif

    #if pivotStrategy == firstElement
        // Return the first element as the pivot
        return arr[low];
    #endif

    #if pivotStrategy == lastElement
        // Return the last element as the pivot
        return arr[high];
    #endif

    #if pivotStrategy == middleElement
        // Calculate the middle index and return the element at that index
        int mid = low + (high - low) / 2;
        return arr[mid];
    #endif

    #if pivotStrategy == randomElement
        // Seed the random number generator and select a random index between low and high
        srand(time(0));
        int randomIndex = low + rand() % (high - low + 1);
        return arr[randomIndex];
    #endif
}


/*
Name        : kthSmallest()
Description : Computes the kth smallest element in an array
Arguments   : The array, the size of the array and the value of k, in that order
Return      : The kth smallest element in the array if found, else -1
*/
int kthSmallest(int arr[], int n, int k) {
    
    // Initialize the required local variables
    int low = 0, mid, high = n - 1, left = -1, right = -1;

    // Select the pivot element and partition the array around it
    while(low <= high) {
        int pivot = selectPivot(arr, low, high);
        left = low;
        right = high;

        // Partition the array around the pivot
        while(left <= right) {
            while(arr[left] < pivot)
                left++;
            while(arr[right] > pivot)
                right--;
            if(left <= right) {
                swap(arr[left], arr[right]);
                left++;
                right--;
            }
        }

        // Check if the kth smallest element is found
        if(k - 1 <= right)
            high = right;
        else if(k - 1 >= left)
            low = left;
        else
            return pivot;
    }

    // Return -1 if the kth smallest element is not found
    return -1;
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
    int n, k;
    input >> n >> k;
    int *arr = new int[n];
    for(int i = 0; i < n; i++)
        input >> arr[i];

    // Close the input file
    input.close();

    // Call the subroutine to calculate the kth smallest element
    int result = kthSmallest(arr, n, k);

    // Open the output file
    ofstream output;
    output.open("Output.txt");

    // Write the result to the output file
    output << result;
    
    // Delete the array, close the output file and return
    delete[] arr;
    output.close();
    return 0;
}