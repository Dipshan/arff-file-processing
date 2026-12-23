// CS 584 - Data Mining
// CA2 - Processing ARFF file

// Author:
// Deepshan Adhikari
// deepadh@siue.edu
// Student ID: 800846035

// File: main.cpp
// Description:
// - ARFF (Attribute Relation File Format) parser program for machine learning data files.
// - Reads training data from ARFF files and displays attributes and data in the required format.
// - Handles contact-lenses.arff files, restaurant.arff, and weather.nominal.arff as specified.

// Data Structure:
// Uses structs and vectors to store the ARFF data.
// The Attribute struct holds each attribute's name and its possible values in a vector<string>.
// This makes it easy to access attribute information and find value indices.
// The main data is stored as vector<vector<string>> where each inner vector represents a row with the actual string values.

// Compilation Instruction:
// To compile and run this program:
// Using GCC compiler (recommended):
// Linux/Mac:
//   g++ -std=c++11 main.cpp -o arff_parser && ./arff_parser
// Windows (Command Prompt):
//   g++ -std=c++11 main.cpp -o arff_parser.exe && arff_parser.exe
// Windows (PowerShell):
//   g++ -std=c++11 main.cpp -o arff_parser.exe; .\arff_parser.exe
// Using clang (alternative compiler):
//   clang++ -std=c++11 main.cpp -o arff_parser && ./arff_parser
// Note:
// - Requires C++11 or later (uses range-based for loops).
// - In IDEs (VS Code, CLion, etc.), simply click the 'Run' or 'Play' button.
// - Make sure ARFF files are in the same directory as the executable.

#include <iostream>   // For input/output operations (cin, cout)
#include <fstream>    // For file input/output operations (ifstream)
#include <string>     // For using string data type
#include <vector>     // For using dynamic arrays (vectors)
#include <sstream>    // For string stream operations (splitting strings)
#include <iomanip>    // For output formatting (setw for column alignment)

using namespace std;

// Structure to store attribute information
struct Attribute {
    string name; // Attribute name (e.g., "Alt", "Price")
    vector<string> values; // Possible values for this attribute
};

// Structure to hold all parsed ARFF data (relationName, attributes, data)
struct ARFFData {
    string relationName; // Name of the dataset
    vector<Attribute> attributes; // List of all attributes
    vector<vector<string> > data; // Actual data values (rows and columns)
    bool fileOpened; // Flag to check if file was opened successfully
};

// Remove leading/trailing spaces from a string
string trim(const string &str) {
    if (str.empty()) return str;
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

// Parse an ARFF file and return the data structure
ARFFData parseARFF(const string &filename) {
    ARFFData arff; // Structure to hold all parsed ARFF data (relationName, attributes, data)
    ifstream file(filename); // Input file stream to read the ARFF file
    string line; // Temporary variable to store each line read from the file
    bool inData = false; // Flag to track when we're inside the @data section
    arff.fileOpened = false; // Initialize file opened flag to false (will be set to true if file opens successfully)

    // Check if file can be opened
    if (!file.is_open()) {
        return arff; // Return with fileOpened = false
    }

    arff.fileOpened = true; // File opened successfully

    // Read file line by line
    while (getline(file, line)) {
        // Skip empty lines and comments
        if (line.empty() || line[0] == '%')
            continue;

        // Convert to lowercase for checking
        string lower = line;
        for (char &c: lower) c = tolower(c);

        // Parse @relation - dataset name
        if (lower.find("@relation") == 0) {
            size_t pos = line.find(' ');
            if (pos != string::npos)
                arff.relationName = trim(line.substr(pos + 1));
        }
        // Parse @attribute - attribute definitions
        else if (lower.find("@attribute") == 0) {
            Attribute attr;

            size_t spacePos = line.find(' ');
            size_t bracePos = line.find('{', spacePos);

            if (bracePos != string::npos) {
                // Extract attribute name
                attr.name = trim(line.substr(spacePos + 1, bracePos - spacePos - 1));

                // Extract values between curly braces
                size_t closeBracePos = line.find('}', bracePos);
                string valuesStr = line.substr(bracePos + 1, closeBracePos - bracePos - 1);

                // Split values by comma
                stringstream ss(valuesStr);
                string value;
                while (getline(ss, value, ',')) {
                    attr.values.push_back(trim(value));
                }
            }

            arff.attributes.push_back(attr); // Add attribute to list
        }
        // @data marks start of actual data
        else if (lower.find("@data") == 0) {
            inData = true;
        }
        // Parse data rows
        else if (inData && !line.empty()) {
            vector<string> row;
            stringstream ss(line);
            string value;

            while (getline(ss, value, ',')) {
                row.push_back(trim(value));
            }

            if (!row.empty()) {
                arff.data.push_back(row);
            }
        }
    }

    file.close();
    return arff;
}

// Print the parsed ARFF data in the required format
void printARFF(const ARFFData &arff) {
    if (arff.attributes.empty()) return;

    // Print number of attributes and examples
    cout << arff.attributes.size() << " attributes" << endl;
    cout << arff.data.size() << " examples" << endl << endl;

    // Print attribute information
    cout << "Attribute(#): values" << endl;
    for (size_t i = 0; i < arff.attributes.size(); i++) {
        cout << arff.attributes[i].name << "(" << arff.attributes[i].values.size() << "): ";
        for (size_t j = 0; j < arff.attributes[i].values.size(); j++) {
            cout << arff.attributes[i].values[j];
            if (j < arff.attributes[i].values.size() - 1)
                cout << " ";
        }
        cout << endl;
    }

    cout << endl;

    // Print relation name
    cout << arff.relationName << endl;

    // Calculate maximum width for each column for consistent spacing
    vector<size_t> colWidths;
    if (!arff.data.empty()) {
        colWidths.resize(arff.data[0].size(), 0);

        // Find the longest value in each column
        for (size_t c = 0; c < arff.data[0].size(); c++) {
            for (size_t r = 0; r < arff.data.size(); r++) {
                if (c < arff.data[r].size()) {
                    if (arff.data[r][c].length() > colWidths[c]) {
                        colWidths[c] = arff.data[r][c].length();
                    }
                }
            }
            // Add 2 spaces padding
            colWidths[c] += 2;
        }
    }

    // Print data rows with consistent spacing
    for (size_t r = 0; r < arff.data.size(); r++) {
        for (size_t c = 0; c < arff.data[r].size(); c++) {
            cout << left << setw(colWidths[c]) << arff.data[r][c];
        }
        cout << endl;
    }
}

int main() {
    string filename;
    bool validFile = false;
    ARFFData data;

    while (!validFile) {
        cout << "Please enter name of the data file: ";
        cin >> filename;
        cout << endl;

        data = parseARFF(filename);

        if (!data.fileOpened) {
            cout << "Error: Could not open file " << filename << endl << endl;
        } else if (data.attributes.empty() || data.data.empty()) {
            cout << "No valid data found in " << filename << endl << endl;
        } else {
            validFile = true;
            printARFF(data);
        }
    }

    cout << "\nPress any key to continue...";
    cin.ignore();
    cin.get();

    return 0;
}
