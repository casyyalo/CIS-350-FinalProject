# CIS-350-FinalProject

Project Topic: 
- Earthquake Alert and Search Engine

Group Members:
- Carl Yalo
- Aneri Shah
- Amadou Ba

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