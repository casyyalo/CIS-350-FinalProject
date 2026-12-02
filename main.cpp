#include <iostream>
#include <vector>
#include "Earthquake.h"
#include "EarthquakeArray.h"
#include "BST.h"
#include "AVLTree.h"

using namespace std;

// creates an earthquake from the given values (dummy test data)
Earthquake makeEarthquake(string id, string time, double magnitude, string place) {
    Earthquake earthquake;
    earthquake.id = id;
    earthquake.time = time;
    earthquake.magnitude = magnitude;
    earthquake.place = place;
    return earthquake;
}

// prints one earthquake on a single line
void printEarthquake(const Earthquake& earthquake) {
    cout << "  Mag" << earthquake.magnitude << "  " << earthquake.id << "  " << earthquake.time << "  " << earthquake.place << endl;
}

void printList(const vector<Earthquake>& list) {
    if (list.empty()) {
        cout << "  (none)" << endl;
    }
    for (const Earthquake& earthquake : list) {
        printEarthquake(earthquake);
    }
}

int main() {
    // test data, sorted by magnitude on purpose:
    // inserting sorted data is the worst case for a plain BST
    vector<Earthquake> testData;
    testData.push_back(makeEarthquake("test1", "2025-01-01T00:00:00Z", 2.1, "Place A"));
    testData.push_back(makeEarthquake("test2", "2025-01-02T00:00:00Z", 3.4, "Place B"));
    testData.push_back(makeEarthquake("test3", "2025-01-03T00:00:00Z", 4.5, "Place C"));
    testData.push_back(makeEarthquake("test4", "2025-01-04T00:00:00Z", 4.5, "Place D")); // same magnitude as test3
    testData.push_back(makeEarthquake("test5", "2025-01-05T00:00:00Z", 5.8, "Place E"));
    testData.push_back(makeEarthquake("test6", "2025-01-06T00:00:00Z", 6.7, "Place F"));
    testData.push_back(makeEarthquake("test7", "2025-01-07T00:00:00Z", 7.9, "Place G"));

    EarthquakeArray array;
    BST bst;
    AVLTree avl;

    for (const Earthquake& earthquake : testData) {
        array.insertEarthquake(earthquake);
        bst.insertEarthquake(earthquake);
        avl.insertEarthquake(earthquake);
    }

    //size and height
    cout << "--- Size and height ---" << endl;
    cout << "Array size: " << array.getSize() << endl;
    cout << "BST size:   " << bst.getSize() << ", height: " << bst.getHeight() << endl;
    cout << "AVL size:   " << avl.getSize() << ", height: " << avl.getHeight() << endl;
    cout << "(expected: size 7, BST height 7, AVL height 3)" << endl << endl;

    // duplicates (trees should ignore them)
    cout << "--- Inserting test3 again ---" << endl;
    bst.insertEarthquake(testData[2]);
    avl.insertEarthquake(testData[2]);
    cout << "BST size: " << bst.getSize() << ", AVL size: " << avl.getSize() << " (expected: 7 for both)" << endl << endl;

    //search by id 
    cout << "--- Search by id 'test5' ---" << endl;
    const Earthquake* found;

    found = array.searchById("test5");
    cout << "Array:"; if (found) printEarthquake(*found); else cout << "  not found" << endl;
    found = bst.searchById("test5");
    cout << "BST:  "; if (found) printEarthquake(*found); else cout << "  not found" << endl;
    found = avl.searchById("test5");
    cout << "AVL:  "; if (found) printEarthquake(*found); else cout << "  not found" << endl;

    cout << "Search for missing id 'nope' (expected: not found)" << endl;
    found = avl.searchById("nope");
    cout << "AVL:  "; if (found) printEarthquake(*found); else cout << "  not found" << endl;
    cout << endl;

    // search by key (magnitude + id), trees only
    cout << "--- Search by magnitude 4.5 and id 'test4' ---" << endl;
    found = avl.search(4.5, "test4");
    cout << "AVL:  "; if (found) printEarthquake(*found); else cout << "  not found" << endl;
    cout << endl;

    // range query
    cout << "Magnitudes in [4.0, 6.0] (expected: test3, test4, test5)" << endl;
    cout << "Array:" << endl;
    printList(array.rangeQueryByMagnitude(4.0, 6.0));
    cout << "BST:" << endl;
    printList(bst.rangeQueryByMagnitude(4.0, 6.0));
    cout << "AVL:" << endl;
    printList(avl.rangeQueryByMagnitude(4.0, 6.0));
    cout << endl;

    // top k
    cout << "--- Top 3 magnitudes (expected: test7, test6, test5) ---" << endl;
    cout << "Array:" << endl;
    printList(array.getTopKMagnitudes(3));
    cout << "BST:" << endl;
    printList(bst.getTopKMagnitudes(3));
    cout << "AVL:" << endl;
    printList(avl.getTopKMagnitudes(3));
    cout << endl;

    // in-order (trees only) 
    cout << "--- AVL in-order (should be sorted by magnitude) ---" << endl;
    printList(avl.inOrder());

    return 0;
}
