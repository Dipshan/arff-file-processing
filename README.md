# CS 584 – Data Mining

## CA2 – Processing ARFF File

## Authors:

### Deepshan Adhikari

### deepadh@siue.edu

### Student ID: 800846035

## Project Description

This project implements a C++ program that reads and processes datasets stored in ARFF (Attribute Relation File Format). The program extracts the relation name, attributes, possible attribute values, and dataset records, then displays the information in a structured format.

The program uses structures and vectors to store the parsed information and supports the three sample datasets provided with the assignment.

## Features

- Reads ARFF files and extracts dataset information.
- Identifies the relation name.
- Reads attribute names and their possible nominal values.
- Stores dataset records using two-dimensional vectors.
- Displays the number of attributes and examples.
- Prints attribute names and their possible values.
- Displays dataset records in an aligned table format.
- Handles file-opening errors and invalid or empty datasets.
- Prompts the user to enter another filename if the requested file cannot be processed.

## Data Structures

The program uses two structures:

**1. Attribute**

Stores the name of an attribute and its possible values using a vector of strings.

**2. ARFFData**

Stores the relation name, a vector of attributes, the dataset records, and a Boolean flag indicating whether the file was opened successfully.

The actual dataset is stored using `vector<vector<string>>`, where each inner vector represents one data record.

Using structures and vectors makes the implementation simple, organized, and flexible. Vectors allow the program to handle datasets with different numbers of attributes and records without requiring fixed-size arrays. However, storing values as strings requires additional processing if numerical calculations or more complex data operations are needed.

## Project Files

```text
arff-file-processing/
    │
    ├── contact-lenses.arff    # Contact lenses dataset
    ├── main.cpp               # C++ source code implementing the ID3 algorithm
    ├── README.md              # Project description and instructions
    ├── restaurant.arff        # Restaurant dataset
    └── weather.nominal.arff   # Weather dataset
```

### Requirements

- C++ compiler supporting C++11 or later.
- GCC, Clang, or Microsoft Visual C++ 2017 or above.
- The provided ARFF dataset files.

### Compilation and Execution

Compile the program:

```bash
g++ -std=c++11 main.cpp -o arff_parser
```

Run the program:

```bash
./arff_parser
```

### Input Files

The program supports the three sample ARFF datasets provided for this assignment:

| Dataset              | Attributes | Examples |
| -------------------- | ---------: | -------: |
| weather.nominal.arff |          5 |       14 |
| contact-lenses.arff  |          5 |       24 |
| restaurant.arff      |         11 |       12 |

### Program Execution

After starting the program, enter the name of an ARFF file when prompted:

```text
Please enter name of the data file: restaurant.arff
```

The program displays:

1. Number of attributes.
2. Number of examples.
3. Attribute names and their possible values.
4. Relation name.
5. Dataset records in a formatted table.

If the file cannot be opened or does not contain valid data, the program displays an error message and prompts the user to enter another filename.

### Notes

- Keep the ARFF input files in the same directory as the executable, or provide an appropriate file path.
- The current implementation processes nominal attributes with values enclosed in curly braces.
- The program reads comma-separated data records and stores their values as strings.
- The program pauses before exiting after successfully processing a dataset.
