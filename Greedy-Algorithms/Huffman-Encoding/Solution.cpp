// Include the required header files
#include<iostream>
#include<fstream>
#include<limits>
#include<vector>
#include<queue>
#include <functional>
using namespace std;

// Define the structure for the nodes of the Huffman tree
typedef struct node {
    char ch;
    int freq;
    node *left, *right;
    
    node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
} node;

/*
Name        : huffmanEncoding()
Description : Computes the Huffman encoding for the given array of frequencies
Arguments   : The array of frequencies
Return      : A vector of strings denoting the Huffman codes
*/
vector<string> huffmanEncoding(int arr[26]) {
    
    // Initialize the required local variables
    vector<string> codes(26, "");
    priority_queue<node*, vector<node*>, function<bool(node*, node*)>> pq([](node* a, node* b) {
        return a->freq > b->freq;
    });
    
    // Insert all the characters with non-zero frequencies
    for(int i = 0; i < 26; i++)
        if(arr[i] > 0) 
            pq.push(new node('a' + i, arr[i]));
    
    // Build the Huffman tree
    while(pq.size() > 1) {
        node *left = pq.top(); 
        pq.pop();
        node *right = pq.top(); 
        pq.pop();
        node *parent = new node('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        pq.push(parent);
    }

    // Traverse the Huffman tree and assign codes to each character
    function<void(node*, string)> assignCodes = [&](node* root, string code) {
        if(!root) 
            return;
        if(root->ch != '\0')
            codes[root->ch - 'a'] = code;
        else {
            assignCodes(root->left, code + "0");
            root->left = nullptr;  // Avoid double deletion
            assignCodes(root->right, code + "1");
            root->right = nullptr;  // Avoid double deletion
        }
        delete root;  // Free the memory allocated for the node
        return;
    };
    assignCodes(pq.top(), "");

    // Return the vector of codes
    return codes;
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
    int n, arr[26] = {0}, actualBytes = 0, compressedBits = 0;
    char ch;
    input >> n;
    for(int i = 0; i < n; i++) {
        input.ignore(numeric_limits<streamsize>::max(), '\n');
        input >> ch;
        input >> arr[ch - 'a'];
        actualBytes += arr[ch - 'a'];
    }

    // Close the input file
    input.close();

    // Call the subroutine to compute the huffman encoding
    vector<string> result = huffmanEncoding(arr);

    // Open the output file and set precision for floating point numbers
    ofstream output;
    output.open("Output.txt");
    output.setf(ios::fixed, ios::floatfield);
    output.precision(2);

    // Write the output to the output file
    for(int i = 0; i < result.size(); i++) {
        if(result[i] == "")
            continue;
        output << char('a' + i) << ' ' << result[i] << endl;
        compressedBits += (arr[i] * result[i].length());
    }
    double compressionRatio = compressedBits / (actualBytes * 8.0);
    output << (1 - compressionRatio) * 100.0 << "%";

    // Close the output file and return
    output.close();
    return 0;
}