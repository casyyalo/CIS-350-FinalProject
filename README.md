# Earthquake Alert and Search Engine
> Data structures class project
>
A C++ project comparing how different data structures affect the storage, searching, sorting and retrieval of earthquake records.

**Group Members**
- Carl Yalo
- Aneri Shah
- Amadou Ba

## Problem Statement
Earthquake catalogs contain thousands of earthquake records that need to be stored, searched, and retrieved efficiently. As these datasets grow, choosing the efficient data structure becomes increasingly important.

**Project goal:** Evaluate how different data structures affect the efficiency of storing, searching, sorting, and retrieving earthquake records.

## Dataset
- Source: U.S. Geological Survey (USGS)
- Format: CSV
- Sample size: 4 batches totaling 58,919 earthquake records

Each earthquake record its ID, time, magnitude, and location.

## Data Structures
This project compares four data structures:

 - **Dynamic Array (vector):** Stores earthquake records and supports insertion, deletion, ID searches, storing magnitudes, magnitude range queries, and top-K retrieval
 - **Binary Search Tree (BST):** Organizes records by magnitude, using earthquake ID to break ties. Supports searching, range queries, and top-K retrieval
 - **AVL Tree:** Extends the BST by automatically balancing the tree after insertions using rotations, helping maintain efficient operations.
 - **Max Heap:** Maintains the largest earthquake magnitude at the root, allowing efficient access to the maximum element. Useful for retrieving high-magnitude earthquakes
 

## Features

 - Load earthquake records from four CSV dataset batches
 - Add new earthquake records during program execution
 - Delete existing earthquake records during program execution
 - Search for an earthquake by its unique ID
 - Find earthquakes within a specified magnitude range
 - Retrieve the top-K earthquakes with the highest magnitudes
 - Compare the performance of different data structures

***Note:** Adding or deleting records does not modify the original CSV files. Changes will be made to the user_data.csv.

## COMPILE INSTRUCTIONS
**Requirements:** A C++ compiler that supports C++17.

Compile the project:

    g++ -std=c++17 *.cpp -o main.exe


Run the program:
Windows (Powershell):

    .\main.ex


## BENCHMARK RESULTS
The following results compare the dynamic array, BST, AVL tree, and max heap using 58,919 earthquake records across four CSV batches.

Average of 10 runs, same inputs for every data structure.

| Operation | Array (`EarthquakeArray`) | BST | AVL Tree | Max-Heap | Notes |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Insert All Records** | 24,628.0 us | 364,780.3 us | 77,355.9 us | 55,152.1 us | BST height: 679 vs. AVL height: 19 |
| **Search by ID** (`us6000p6ev`) | 355.7 us | 4,453.1 us | 4,152.1 us | 90.7 us | None are keyed by ID, so all 4 scan by ID |
| **Search by Magnitude** (`6.0`) | 400.4 us | 56.3 us | 53.6 us | 473.4 us | 74 matches; magnitude is the trees' key, so they follow one path instead of scanning |
| **Search by Magnitude** (`4.5`) | 3,465.1 us | 3,407.9 us | 3,164.9 us | 3,374.6 us | 4,224 matches; copying the results dominates, so the gap is small |
| **Range Query** (`[5.0, 7.0]`) | 2,852.6 us | 2,973.9 us | 2,874.2 us | 2,860.2 us | 4,123 matches returned; copying the results dominates, so all 4 are close |
| **Range Query** (`[7.0, 9.0]`) | 377.2 us | 23.9 us | 20.0 us | 393.4 us | 31 matches; the trees skip straight to the range, the array and heap still check every record |
| **Range Query** (`[8.5, 9.0]`) | 322.9 us | 2.2 us | 2.1 us | 340.6 us | 1 match |
| **Top-K Magnitudes** (`K = 5`) | 158,443.3 us | 12.1 us | 7.7 us | 8.6 us | Trees are already ordered by magnitude; the heap only checks a few candidates |

<img width="482" height="135" alt="Screenshot 2026-12-07 193055" src="https://github.com/user-attachments/assets/d0bead66-acc5-4b4e-9869-44ca8e367e94" />


*Benchmark times are reported in microseconds (us). Results reflect the tested dataset and implementation*
