# CIS-350-FinalProject

Project Topic: 
- Earthquake Alert and Search Engine

Group Members:
- Carl
- Aneri
- Amadou

# COMPILE INSTRUCTIONS

To compile the cpp file:     g++ -std=c++17 *.cpp -o main.exe
Run the cpp file:            ./main.exe


# BENCHMARK RESULTS (4 BATCHES - 58,919 RECORDS)

Average of 10 runs, same inputs for every data structure.

| Operation | Array (`EarthquakeArray`) | BST | AVL Tree | Max-Heap | Notes |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Insert All Records** | 24,628.0 us | 364,780.3 us | 77,355.9 us | 55,152.1 us | BST height: 679 vs. AVL height: 19 |
| **Search by ID** (`us6000p6ev`) | 355.7 us | 4,453.1 us | 4,152.1 us | 90.7 us | None are keyed by ID, so all 4 scan by ID |
| **Search by Magnitude** (`6.0`) | 400.4 us | 56.3 us | 53.6 us | 473.4 us | 74 matches; magnitude is the trees' key, so they follow one path instead of scanning |
| **Search by Magnitude** (`4.5`) | 3,465.1 us | 3,407.9 us | 3,164.9 us | 3,374.6 us | 4,224 matches; copying the results dominates, so the gap is small |
| **Range Query** (`[5.0, 7.0]`) | 2,852.6 us | 2,973.9 us | 2,874.2 us | 2,860.2 us | 4,123 matches returned |
| **Top-K Magnitudes** (`K = 5`) | 158,443.3 us | 12.1 us | 7.7 us | 8.6 us | Trees are already ordered by magnitude; the heap only checks a few candidates |