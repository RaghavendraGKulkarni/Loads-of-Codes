// Include the required header files
#include<iostream>
#include<fstream>
#include<vector>
#include<queue>
using namespace std;

/*
Name        : median()
Description : Computes the median of an unsorted array
Arguments   : An array of integers and a positive integer denoting the size of the array, in that order
Return      : A double denoting the median of the array
*/
double median(int arr[], int n) {

    // Initialize the required local variables
    priority_queue<int> left;
    priority_queue<int, vector<int>, greater<int>> right;
    double result = arr[0];
    
    // Loop through the array to find the median
    for(int i = 1; i < n; i++) {

        // If number less than median, add it to left
        if(arr[i] < result) {
            left.push(arr[i]);
            if(i % 2 == 1) {
                right.push(result);
                result = (left.top() + right.top())/2.0;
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
                result = (left.top() + right.top())/2.0;
            }
            else {
                result = right.top();
                right.pop();
            }
        }
    }

    // Return the result
    return result;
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

    // Call the subroutine to find the median of the array
    double result = median(arr, n);

    // Open the output file
    ofstream output;
    output.open("Output.txt");

    // Write the output to the output file
    output << result;
    
    // Delete the array, close the output file and return
    delete[] arr;
    output.close();
    return 0;
}