# Kth smallest element using Quickselect
## Description:
### Given an unsorted array of n elements and a positive integer k, the program finds the kth smallest element (1-indexed) of the array, using the Divide and Conquer (Quickselect) paradigm
## Input Format:
* The first line should contain a positive integer n and an integer k denoting the size of the array and the element to be found respectively
* The second line should contain n space separated integers denoting the array
## Output Format:
* The first and the only line will contain a single integer denoting the kth smallest element of the array
* If the element is not found, -1 is printed
## Time Complexity: 
* O(n)
## Space Complexity: 
* O(n) for median element pivot strategy
* O(1) for every other strategy