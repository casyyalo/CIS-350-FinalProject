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

# COMPILE INSTRUCTIONS

To compile the cpp file:     g++ -std=c++17 *.cpp -o main.exe
Run the cpp file:            ./main.exe


# BENCHMARK RESULTS (4 BATCHES - 58,919 RECORDS)

| Operation | Array (`EarthquakeArray`) | BST | AVL Tree | Notes |
| :--- | :--- | :--- | :--- | :--- |
| **Insert All Records** | 8,079.08 us | 453,238.25 us | 77,260.08 us | BST height: 679 vs. AVL height: 19 |
| **Search by ID** (`us6000p6ev`) | 2,878.4 us | 13,544.2 us | 9,325.8 us | Trees are keyed by magnitude, so all 3 scan by ID |
| **Range Query** (`[5.0, 7.0]`) | 8,238.3 us | 8,374.5 us | 8,785.4 us | 4,123 matches returned |
| **Top-K Magnitudes** (`K = 5`) | 50,171.7 us | 83.4 us | 95.5 us | Trees are already ordered by magnitude |
