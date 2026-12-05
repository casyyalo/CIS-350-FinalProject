#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include "Earthquake.h"
#include "EarthquakeArray.h"
#include "BST.h"
#include "AVLTree.h"

using namespace std;
using namespace std::chrono;

// Creates an Earthquake struct from given values
Earthquake makeEarthquake(string id, string time, double magnitude, string place) {
    Earthquake earthquake;
    earthquake.id = id;
    earthquake.time = time;
    earthquake.magnitude = magnitude;
    earthquake.place = place;
    return earthquake;
}

// Prints one earthquake on a single line
void printEarthquake(const Earthquake& earthquake) {
    cout << "  Mag " << fixed << setprecision(1) << earthquake.magnitude
         << " | ID: " << earthquake.id
         << " | " << earthquake.time
         << " | " << earthquake.place << endl;
}

// Prints a list of earthquakes 
void printList(const vector<Earthquake>& list, int maxDisplay = 10) {
    if (list.empty()) {
        cout << "  (none)" << endl;
        return;
    }
    int limit = min(static_cast<int>(list.size()), maxDisplay);
    for (int i = 0; i < limit; ++i) {
        printEarthquake(list[i]);
    }
    if (static_cast<int>(list.size()) > maxDisplay) {
        cout << "  ... and " << (list.size() - maxDisplay) << " more results." << endl;
    }
}

// Splits a CSV line while respecting commas inside double quotes (e.g., "Tobelo, Indonesia")
vector<string> parseCSVLine(const string& line) {
    vector<string> fields;
    string current;
    bool inQuotes = false;

    for (char c : line) {
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            fields.push_back(current);
            current.clear();
        } else {
            current += c;
        }
    }
    fields.push_back(current);
    return fields;
}

// Loads USGS earthquake records from a CSV file into a vector
bool loadCSV(const string& filename, vector<Earthquake>& records) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open " << filename << endl;
        return false;
    }

    string line;
    getline(file, line); // Skip CSV header row

    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<string> cols = parseCSVLine(line);
        // USGS columns: 0 = time, 4 = mag, 11 = id, 13 = place
        if (cols.size() <= 13 || cols[4].empty()) continue;

        try {
            double mag = stod(cols[4]);
            records.push_back(makeEarthquake(cols[11], cols[0], mag, cols[13]));
        } catch (...) {
            continue; // Skip any malformed numeric row
        }
    }
    return true;
}


void runDummyTests() {
    vector<Earthquake> testData;
    testData.push_back(makeEarthquake("test1", "2025-01-01T00:00:00Z", 2.1, "Place A"));
    testData.push_back(makeEarthquake("test2", "2025-01-02T00:00:00Z", 3.4, "Place B"));
    testData.push_back(makeEarthquake("test3", "2025-01-03T00:00:00Z", 4.5, "Place C"));
    testData.push_back(makeEarthquake("test4", "2025-01-04T00:00:00Z", 4.5, "Place D"));
    testData.push_back(makeEarthquake("test5", "2025-01-05T00:00:00Z", 5.8, "Place E"));
    testData.push_back(makeEarthquake("test6", "2025-01-06T00:00:00Z", 6.7, "Place F"));
    testData.push_back(makeEarthquake("test7", "2025-01-07T00:00:00Z", 7.9, "Place G"));

    EarthquakeArray array;
    BST bst;
    AVLTree avl;

    for (const Earthquake& eq : testData) {
        array.insertEarthquake(eq);
        bst.insertEarthquake(eq);
        avl.insertEarthquake(eq);
    }

    cout << "\n--- Unit Test: Size & Height ---" << endl;
    cout << "Array size: " << array.getSize() << endl;
    cout << "BST size:   " << bst.getSize() << ", height: " << bst.getHeight() << endl;
    cout << "AVL size:   " << avl.getSize() << ", height: " << avl.getHeight() << endl;

    cout << "\n--- Unit Test: Search by ID 'test5' ---" << endl;
    const Earthquake* found = array.searchById("test5");
    cout << "Array: "; if (found) printEarthquake(*found); else cout << "not found\n";
    found = bst.searchById("test5");
    cout << "BST:   "; if (found) printEarthquake(*found); else cout << "not found\n";
    found = avl.searchById("test5");
    cout << "AVL:   "; if (found) printEarthquake(*found); else cout << "not found\n";

    cout << "\n--- Unit Test: Magnitudes in [4.0, 6.0] ---" << endl;
    printList(avl.rangeQueryByMagnitude(4.0, 6.0));

    cout << "\n--- Unit Test: Top 3 Magnitudes ---" << endl;
    printList(avl.getTopKMagnitudes(3));
}

int main() {
    EarthquakeArray eqArray;
    BST eqBST;
    AVLTree eqAVL;
    // carl's spot for heap 
   

    vector<Earthquake> rawRecords;
    int numBatches = 1;

    cout << "===============================================" << endl;
    cout << "   Earthquake Alert & Search Engine (CIS-350)  " << endl;
    cout << "===============================================" << endl;
    cout << "How many CSV batches to load (1 to 4)? ";
    cin >> numBatches;
    if (numBatches < 1) numBatches = 1;
    if (numBatches > 4) numBatches = 4;

    for (int i = 1; i <= numBatches; ++i) {
        string path = "dataset/batch" + to_string(i) + ".csv";
        loadCSV(path, rawRecords);
    }
    cout << "\nLoaded " << rawRecords.size() << " total records from CSV." << endl;

    // Benchmark Insertions
    auto t1 = high_resolution_clock::now();
    for (const auto& eq : rawRecords) eqArray.insertEarthquake(eq);
    auto t2 = high_resolution_clock::now();
    double arrayInsertUs = duration<double, micro>(t2 - t1).count();

    t1 = high_resolution_clock::now();
    for (const auto& eq : rawRecords) eqBST.insertEarthquake(eq);
    t2 = high_resolution_clock::now();
    double bstInsertUs = duration<double, micro>(t2 - t1).count();

    t1 = high_resolution_clock::now();
    for (const auto& eq : rawRecords) eqAVL.insertEarthquake(eq);
    t2 = high_resolution_clock::now();
    double avlInsertUs = duration<double, micro>(t2 - t1).count();

    cout << fixed << setprecision(2);
    cout << "\n--- Insertion Benchmark (" << eqAVL.getSize() << " unique records) ---" << endl;
    cout << "Array Insert: " << arrayInsertUs << " us" << endl;
    cout << "BST Insert:   " << bstInsertUs << " us (Height: " << eqBST.getHeight() << ")" << endl;
    cout << "AVL Insert:   " << avlInsertUs << " us (Height: " << eqAVL.getHeight() << ")" << endl;

    int choice = 0;
    do {
        cout << "\n==================== MENU =====================" << endl;
        cout << "1. Search Earthquake by ID" << endl;
        cout << "2. Magnitude Range Query [minMag, maxMag]" << endl;
        cout << "3. Top-K Highest Magnitude Earthquakes" << endl;
        cout << "4. Run Carl's Unit Tests (Dummy Data)" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string id;
            cout << "Enter USGS Earthquake ID (e.g., us7000pw9v): ";
            cin >> id;

            auto s1 = high_resolution_clock::now();
            const Earthquake* resArray = eqArray.searchById(id);
            auto s2 = high_resolution_clock::now();

            auto s3 = high_resolution_clock::now();
            const Earthquake* resBST = eqBST.searchById(id);
            auto s4 = high_resolution_clock::now();

            auto s5 = high_resolution_clock::now();
            const Earthquake* resAVL = eqAVL.searchById(id);
            auto s6 = high_resolution_clock::now();

            cout << "\n--- Search by ID Results ---" << endl;
            if (resAVL) {
                printEarthquake(*resAVL);
            } else {
                cout << "  No earthquake found with ID: " << id << endl;
            }
            cout << "Array Time: " << duration<double, micro>(s2 - s1).count() << " us" << endl;
            cout << "BST Time:   " << duration<double, micro>(s4 - s3).count() << " us" << endl;
            cout << "AVL Time:   " << duration<double, micro>(s6 - s5).count() << " us" << endl;

        } else if (choice == 2) {
            double minMag, maxMag;
            cout << "Enter minimum magnitude: ";
            cin >> minMag;
            cout << "Enter maximum magnitude: ";
            cin >> maxMag;

            auto s1 = high_resolution_clock::now();
            vector<Earthquake> resArray = eqArray.rangeQueryByMagnitude(minMag, maxMag);
            auto s2 = high_resolution_clock::now();

            auto s3 = high_resolution_clock::now();
            vector<Earthquake> resBST = eqBST.rangeQueryByMagnitude(minMag, maxMag);
            auto s4 = high_resolution_clock::now();

            auto s5 = high_resolution_clock::now();
            vector<Earthquake> resAVL = eqAVL.rangeQueryByMagnitude(minMag, maxMag);
            auto s6 = high_resolution_clock::now();

            cout << "\n--- Range Query [" << minMag << ", " << maxMag << "] (" << resAVL.size() << " matches) ---" << endl;
            printList(resAVL, 10);
            cout << "Array Time: " << duration<double, micro>(s2 - s1).count() << " us" << endl;
            cout << "BST Time:   " << duration<double, micro>(s4 - s3).count() << " us" << endl;
            cout << "AVL Time:   " << duration<double, micro>(s6 - s5).count() << " us" << endl;

        } else if (choice == 3) {
            int k;
            cout << "Enter K (number of top earthquakes): ";
            cin >> k;

            auto s1 = high_resolution_clock::now();
            vector<Earthquake> resArray = eqArray.getTopKMagnitudes(k);
            auto s2 = high_resolution_clock::now();

            auto s3 = high_resolution_clock::now();
            vector<Earthquake> resBST = eqBST.getTopKMagnitudes(k);
            auto s4 = high_resolution_clock::now();

            auto s5 = high_resolution_clock::now();
            vector<Earthquake> resAVL = eqAVL.getTopKMagnitudes(k);
            auto s6 = high_resolution_clock::now();

            cout << "\n--- Top " << k << " Magnitudes ---" << endl;
            printList(resAVL, k);
            cout << "Array Time: " << duration<double, micro>(s2 - s1).count() << " us" << endl;
            cout << "BST Time:   " << duration<double, micro>(s4 - s3).count() << " us" << endl;
            cout << "AVL Time:   " << duration<double, micro>(s6 - s5).count() << " us" << endl;

        } else if (choice == 4) {
            runDummyTests();
        }
    } while (choice != 0);

    return 0;
}