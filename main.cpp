#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <ctime>
#include "Earthquake.h"
#include "EarthquakeArray.h"
#include "BST.h"
#include "AVLTree.h"
#include "MaxHeap.h"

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

// Helpers for adding / removing earthquakes in CSV files

const string USER_BATCH_FILE = "userbatch.csv";
const string CSV_HEADER = "time,latitude,longitude,depth,mag,magType,nst,gap,dmin,rms,net,id,"
                          "updated,place,type,horizontalError,depthError,magError,magNst,status,"
                          "locationSource,magSource";

// Path of original batch file number i (1 to 4)
string batchPath(int i) {
    return "dataset/batch" + to_string(i) + ".csv";
}

// Prints a prompt and reads a whole line of input (so places with spaces work)
string readLine(const string& prompt) {
    cout << prompt;
    string line;
    getline(cin, line);
    // trim spaces at both ends
    size_t start = line.find_first_not_of(" \t\r");
    size_t end = line.find_last_not_of(" \t\r");
    if (start == string::npos) return "";
    return line.substr(start, end - start + 1);
}

// Current UTC time in the same format USGS uses, e.g. 2025-05-01T12:00:00.000Z
string currentTimeUTC() {
    time_t now = time(nullptr);
    char buffer[32];
    strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S.000Z", gmtime(&now));
    return buffer;
}

// Builds one CSV line in the USGS column layout.
// Only time (0), mag (4), id (11), place (13) and type (14) are filled in; the rest are blank.
string toCSVLine(const Earthquake& eq) {
    vector<string> cols(22);
    ostringstream mag;
    mag << eq.magnitude;
    cols[0] = eq.time;
    cols[4] = mag.str();
    cols[11] = eq.id;
    cols[13] = "\"" + eq.place + "\"";
    cols[14] = "earthquake";

    string line = cols[0];
    for (size_t i = 1; i < cols.size(); ++i) {
        line += "," + cols[i];
    }
    return line;
}

// Appends one earthquake to the end of a CSV file (adds the header if the file is new or empty).
// Binary mode keeps Windows from turning "\n" into "\r\n".
bool appendToCSV(const string& path, const Earthquake& eq) {
    bool needsHeader = true;
    bool needsNewline = false;

    ifstream in(path, ios::binary);
    if (in) {
        in.seekg(0, ios::end);
        if (in.tellg() > 0) {
            needsHeader = false;
            in.seekg(-1, ios::end);
            char last;
            in.get(last);
            needsNewline = (last != '\n'); // file doesn't end with a newline yet
        }
    }
    in.close();

    ofstream out(path, ios::app | ios::binary);
    if (!out) return false;
    if (needsHeader) out << CSV_HEADER << "\n";
    else if (needsNewline) out << "\n";
    out << toCSVLine(eq) << "\n";
    return true;
}

// Rewrites a CSV file without the row that has this ID. Returns true if a row was removed.
bool removeFromCSV(const string& path, const string& id) {
    ifstream in(path, ios::binary);
    if (!in) return false;

    vector<string> keptLines;
    string line;
    bool removed = false;
    bool isHeader = true;
    while (getline(in, line)) {
        if (!isHeader && !line.empty()) {
            vector<string> cols = parseCSVLine(line);
            if (cols.size() > 11 && cols[11] == id) {
                removed = true;
                continue; // skip this row
            }
        }
        isHeader = false;
        keptLines.push_back(line);
    }
    in.close();

    if (!removed) return false; // nothing to change, leave the file alone

    ofstream out(path, ios::binary | ios::trunc);
    for (const string& kept : keptLines) {
        out << kept << "\n";
    }
    return true;
}

// Asks the user to type YES before an unsafe change to the original dataset
bool confirmUnsafe() {
    cout << "\n  *** UNSAFE: this permanently edits the original dataset files. ***" << endl;
    cout << "  *** It cannot be undone from the program (only with git).       ***" << endl;
    return readLine("  Type YES to continue: ") == "YES";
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
    MaxHeap heap;

    for (const Earthquake& eq : testData) {
        array.insertEarthquake(eq);
        bst.insertEarthquake(eq);
        avl.insertEarthquake(eq);
        heap.insertEarthquake(eq);
    }

    cout << "\n--- Unit Test: Size & Height ---" << endl;
    cout << "Array size: " << array.getSize() << endl;
    cout << "BST size:   " << bst.getSize() << ", height: " << bst.getHeight() << endl;
    cout << "AVL size:   " << avl.getSize() << ", height: " << avl.getHeight() << endl;
    cout << "Heap size:  " << heap.getSize() << endl;

    cout << "\n--- Unit Test: Search by ID 'test5' ---" << endl;
    const Earthquake* found = array.searchById("test5");
    cout << "Array: "; if (found) printEarthquake(*found); else cout << "not found\n";
    found = bst.searchById("test5");
    cout << "BST:   "; if (found) printEarthquake(*found); else cout << "not found\n";
    found = avl.searchById("test5");
    cout << "AVL:   "; if (found) printEarthquake(*found); else cout << "not found\n";

    cout << "\n--- Unit Test: Search by Magnitude 4.5 (expect test3, test4 from all 4) ---" << endl;
    cout << "Array " << array.searchByMagnitude(4.5).size() << ", BST " << bst.searchByMagnitude(4.5).size()
         << ", AVL " << avl.searchByMagnitude(4.5).size() << ", Heap " << heap.searchByMagnitude(4.5).size() << endl;
    printList(avl.searchByMagnitude(4.5));

    cout << "\n--- Unit Test: Magnitudes in [4.0, 6.0] ---" << endl;
    printList(avl.rangeQueryByMagnitude(4.0, 6.0));

    cout << "\n--- Unit Test: Top 3 Magnitudes ---" << endl;
    printList(avl.getTopKMagnitudes(3));

    cout << "\n--- Unit Test: Top 3 Magnitudes (Max-Heap) ---" << endl;
    printList(heap.getTopKMagnitudes(3));

    cout << "\n--- Unit Test: Remove 'test7' (the max) and 'test3' ---" << endl;
    array.removeById("test7");  array.removeById("test3");
    bst.removeEarthquake(7.9, "test7");  bst.removeEarthquake(4.5, "test3");
    avl.removeEarthquake(7.9, "test7");  avl.removeEarthquake(4.5, "test3");
    heap.removeById("test7");  heap.removeById("test3");
    cout << "Sizes (expect 5): Array " << array.getSize() << ", BST " << bst.getSize()
         << ", AVL " << avl.getSize() << ", Heap " << heap.getSize() << endl;
    cout << "AVL search 'test7' after removal: "
         << (avl.searchById("test7") ? "still found (FAIL)" : "not found (PASS)") << endl;
    cout << "Top 2 after removal (expect test6, test5):" << endl;
    printList(heap.getTopKMagnitudes(2));
}

int main() {
    EarthquakeArray eqArray;
    BST eqBST;
    AVLTree eqAVL;
    MaxHeap eqHeap;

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
        loadCSV(batchPath(i), rawRecords);
    }
    size_t batchRecords = rawRecords.size();

    // Earthquakes added by the user in earlier runs (the file may not exist yet)
    if (ifstream(USER_BATCH_FILE)) {
        loadCSV(USER_BATCH_FILE, rawRecords);
    }
    cout << "\nLoaded " << rawRecords.size() << " total records from CSV ("
         << batchRecords << " from batches, " << (rawRecords.size() - batchRecords)
         << " from " << USER_BATCH_FILE << ")." << endl;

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

    t1 = high_resolution_clock::now();
    for (const auto& eq : rawRecords) eqHeap.insertEarthquake(eq);
    t2 = high_resolution_clock::now();
    double heapInsertUs = duration<double, micro>(t2 - t1).count();

    cout << fixed << setprecision(2);
    cout << "\n--- Insertion Benchmark (" << eqAVL.getSize() << " unique records) ---" << endl;
    cout << "Array Insert: " << arrayInsertUs << " us" << endl;
    cout << "BST Insert:   " << bstInsertUs << " us (Height: " << eqBST.getHeight() << ")" << endl;
    cout << "AVL Insert:   " << avlInsertUs << " us (Height: " << eqAVL.getHeight() << ")" << endl;
    cout << "Heap Insert:  " << heapInsertUs << " us (Size: " << eqHeap.getSize() << ")" << endl;

    int choice = 0;
    do {
        cout << "\n==================== MENU =====================" << endl;
        cout << "1. Search Earthquake by ID" << endl;
        cout << "2. Search Earthquakes by Magnitude" << endl;
        cout << "3. Magnitude Range Query [minMag, maxMag]" << endl;
        cout << "4. Top-K Highest Magnitude Earthquakes" << endl;
        cout << "5. Add Earthquake" << endl;
        cout << "6. Remove Earthquake" << endl;
        cout << "7. Run Legacy Unit Tests (Small Dummy Data)" << endl;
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

            auto s7 = high_resolution_clock::now();
            const Earthquake* resHeap = eqHeap.searchById(id);
            auto s8 = high_resolution_clock::now();

            cout << "\n--- Search by ID Results ---" << endl;
            if (resAVL) {
                printEarthquake(*resAVL);
            } else {
                cout << "  No earthquake found with ID: " << id << endl;
            }
            cout << "Array Time: " << duration<double, micro>(s2 - s1).count() << " us" << endl;
            cout << "BST Time:   " << duration<double, micro>(s4 - s3).count() << " us" << endl;
            cout << "AVL Time:   " << duration<double, micro>(s6 - s5).count() << " us" << endl;
            cout << "Heap Time:  " << duration<double, micro>(s8 - s7).count() << " us" << endl;

        } else if (choice == 2) {
            double magnitude;
            cout << "Enter magnitude (e.g., 4.5): ";
            cin >> magnitude;

            auto s1 = high_resolution_clock::now();
            vector<Earthquake> resArray = eqArray.searchByMagnitude(magnitude);
            auto s2 = high_resolution_clock::now();

            auto s3 = high_resolution_clock::now();
            vector<Earthquake> resBST = eqBST.searchByMagnitude(magnitude);
            auto s4 = high_resolution_clock::now();

            auto s5 = high_resolution_clock::now();
            vector<Earthquake> resAVL = eqAVL.searchByMagnitude(magnitude);
            auto s6 = high_resolution_clock::now();

            auto s7 = high_resolution_clock::now();
            vector<Earthquake> resHeap = eqHeap.searchByMagnitude(magnitude);
            auto s8 = high_resolution_clock::now();

            cout << "\n--- Search by Magnitude " << setprecision(2) << magnitude << " ("<< resAVL.size() << " matches) ---" << endl;
            printList(resAVL, 10);
            cout << "Array Time: " << duration<double, micro>(s2 - s1).count() << " us" << endl;
            cout << "BST Time:   " << duration<double, micro>(s4 - s3).count() << " us" << endl;
            cout << "AVL Time:   " << duration<double, micro>(s6 - s5).count() << " us" << endl;
            cout << "Heap Time:  " << duration<double, micro>(s8 - s7).count() << " us" << endl;

        } else if (choice == 3) {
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

            auto s7 = high_resolution_clock::now();
            vector<Earthquake> resHeap = eqHeap.rangeQueryByMagnitude(minMag, maxMag);
            auto s8 = high_resolution_clock::now();

            cout << "\n--- Range Query [" << minMag << ", " << maxMag << "] (" << resAVL.size() << " matches) ---" << endl;
            printList(resAVL, 10);
            cout << "Array Time: " << duration<double, micro>(s2 - s1).count() << " us" << endl;
            cout << "BST Time:   " << duration<double, micro>(s4 - s3).count() << " us" << endl;
            cout << "AVL Time:   " << duration<double, micro>(s6 - s5).count() << " us" << endl;
            cout << "Heap Time:  " << duration<double, micro>(s8 - s7).count() << " us" << endl;

        } else if (choice == 4) {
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

            auto s7 = high_resolution_clock::now();
            vector<Earthquake> resHeap = eqHeap.getTopKMagnitudes(k);
            auto s8 = high_resolution_clock::now();

            cout << "\n--- Top " << k << " Magnitudes ---" << endl;
            printList(resAVL, k);
            cout << "Array Time: " << duration<double, micro>(s2 - s1).count() << " us" << endl;
            cout << "BST Time:   " << duration<double, micro>(s4 - s3).count() << " us" << endl;
            cout << "AVL Time:   " << duration<double, micro>(s6 - s5).count() << " us" << endl;
            cout << "Heap Time:  " << duration<double, micro>(s8 - s7).count() << " us" << endl;

        } else if (choice == 5) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear the leftover newline

            Earthquake eq;
            eq.id = readLine("Enter a new unique ID (no spaces or commas): ");
            if (eq.id.empty() || eq.id.find_first_of(" ,\"") != string::npos) {
                cout << "  Invalid ID. Nothing was added." << endl;
                continue;
            }
            if (eqArray.searchById(eq.id) != nullptr) {
                cout << "  An earthquake with ID " << eq.id << " already exists. Nothing was added." << endl;
                continue;
            }

            string magText = readLine("Enter magnitude (e.g. 5.4): ");
            try {
                size_t used = 0;
                eq.magnitude = stod(magText, &used);
                if (used != magText.size() || eq.magnitude < -2.0 || eq.magnitude > 10.0) throw 0;
            } catch (...) {
                cout << "  Invalid magnitude (must be a number from -2 to 10). Nothing was added." << endl;
                continue;
            }

            eq.time = readLine("Enter time (e.g. 2025-05-01T12:00:00Z), or leave blank for now: ");
            if (eq.time.empty()) eq.time = currentTimeUTC();
            if (eq.time.find_first_of(",\"") != string::npos) {
                cout << "  Invalid time. Nothing was added." << endl;
                continue;
            }

            eq.place = readLine("Enter place (e.g. 10 km N of Somewhere, Chile): ");
            eq.place.erase(remove(eq.place.begin(), eq.place.end(), '"'), eq.place.end());
            if (eq.place.empty()) eq.place = "Unknown";

            cout << "\nSave to:" << endl;
            cout << "  1. " << USER_BATCH_FILE << " (recommended)" << endl;
            cout << "  2. An original batch file (UNSAFE)" << endl;
            string target = readLine("Choice: ");

            string path = USER_BATCH_FILE;
            if (target == "2") {
                string batchText = readLine("Which batch (1 to 4)? ");
                if (batchText != "1" && batchText != "2" && batchText != "3" && batchText != "4") {
                    cout << "  Invalid batch. Nothing was added." << endl;
                    continue;
                }
                path = batchPath(stoi(batchText));
                if (!confirmUnsafe()) {
                    cout << "  Cancelled. Nothing was added." << endl;
                    continue;
                }
            } else if (target != "1") {
                cout << "  Invalid choice. Nothing was added." << endl;
                continue;
            }

            if (!appendToCSV(path, eq)) {
                cout << "  Error: could not write to " << path << ". Nothing was added." << endl;
                continue;
            }

            auto s1 = high_resolution_clock::now();
            eqArray.insertEarthquake(eq);
            auto s2 = high_resolution_clock::now();
            eqBST.insertEarthquake(eq);
            auto s3 = high_resolution_clock::now();
            eqAVL.insertEarthquake(eq);
            auto s4 = high_resolution_clock::now();
            eqHeap.insertEarthquake(eq);
            auto s5 = high_resolution_clock::now();

            cout << "\n--- Added Earthquake (saved to " << path << ") ---" << endl;
            printEarthquake(eq);
            cout << "Array Time: " << duration<double, micro>(s2 - s1).count() << " us" << endl;
            cout << "BST Time:   " << duration<double, micro>(s3 - s2).count() << " us" << endl;
            cout << "AVL Time:   " << duration<double, micro>(s4 - s3).count() << " us" << endl;
            cout << "Heap Time:  " << duration<double, micro>(s5 - s4).count() << " us" << endl;

        } else if (choice == 6) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear the leftover newline

            string id = readLine("Enter the ID of the earthquake to remove: ");
            const Earthquake* found = eqArray.searchById(id);
            if (found == nullptr) {
                cout << "  No loaded earthquake has ID: " << id << endl;
                continue;
            }
            Earthquake target = *found; // copy it, the pointer is invalid after removal
            cout << "\nFound:" << endl;
            printEarthquake(target);

            cout << "\nRemove from:" << endl;
            cout << "  1. Loaded data and " << USER_BATCH_FILE << " (recommended)" << endl;
            cout << "  2. Loaded data, " << USER_BATCH_FILE << " AND the original batch files (UNSAFE)" << endl;
            string scope = readLine("Choice: ");
            if (scope != "1" && scope != "2") {
                cout << "  Invalid choice. Nothing was removed." << endl;
                continue;
            }
            if (scope == "2" && !confirmUnsafe()) {
                cout << "  Cancelled. Nothing was removed." << endl;
                continue;
            }

            auto s1 = high_resolution_clock::now();
            eqArray.removeById(id);
            auto s2 = high_resolution_clock::now();
            eqBST.removeEarthquake(target.magnitude, id);
            auto s3 = high_resolution_clock::now();
            eqAVL.removeEarthquake(target.magnitude, id);
            auto s4 = high_resolution_clock::now();
            eqHeap.removeById(id);
            auto s5 = high_resolution_clock::now();

            cout << "\n--- Removed Earthquake " << id << " ---" << endl;
            cout << "Array Time: " << duration<double, micro>(s2 - s1).count() << " us" << endl;
            cout << "BST Time:   " << duration<double, micro>(s3 - s2).count() << " us" << endl;
            cout << "AVL Time:   " << duration<double, micro>(s4 - s3).count() << " us" << endl;
            cout << "Heap Time:  " << duration<double, micro>(s5 - s4).count() << " us" << endl;

            bool removedFromFile = false;
            if (removeFromCSV(USER_BATCH_FILE, id)) {
                cout << "Removed from " << USER_BATCH_FILE << "." << endl;
                removedFromFile = true;
            }
            if (scope == "2") {
                for (int i = 1; i <= 4; ++i) {
                    if (removeFromCSV(batchPath(i), id)) {
                        cout << "Removed from " << batchPath(i) << "." << endl;
                        removedFromFile = true;
                    }
                }
            }
            if (!removedFromFile) {
                cout << "Note: it was only removed for this run. It is in an original batch file," << " so it will be loaded again next time (use option 2 to delete it permanently)." << endl;
            }
        } else if (choice == 7) {
            runDummyTests();
        }
    } while (choice != 0);

    return 0;
}
