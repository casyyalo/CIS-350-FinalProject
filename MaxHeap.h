#pragma once
// .h file for a max-heap of earthquakes, ordered by magnitude.
// The largest magnitude is always at the root (index 0).

#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <iostream>
#include <vector>
#include <queue>
#include "Earthquake.h"

using namespace std;

class MaxHeap {
private:
	// The heap is stored in a vector:
	// for the node at index i, its parent is at (i - 1) / 2,
	// its left child is at 2i + 1 and its right child is at 2i + 2
	vector<Earthquake> heap;

	// Moves the node at index i up until its parent is larger or equal
	void heapifyUp(int i);

	// Moves the node at index i down until both children are smaller or equal
	void heapifyDown(int i);

public:
	// Adds an earthquake to the heap (O(log n))
	void insertEarthquake(const Earthquake& earthquake);

	// Returns the number of earthquakes in the heap
	int getSize() const;

	// Returns true if the heap has no earthquakes
	bool isEmpty() const;

	// Returns the highest-magnitude earthquake without removing it
	// (call only when the heap is not empty)
	Earthquake peekMax() const;

	// Removes and returns the highest-magnitude earthquake (O(log n))
	// (call only when the heap is not empty)
	Earthquake extractMax();

	// Finds an earthquake by ID, returns nullptr if not found.
	// A heap is not ordered by ID, so this checks every earthquake: O(n)
	const Earthquake* searchById(const string& id) const;

	// Returns all earthquakes with exactly this magnitude (in heap order, not sorted).
	// A heap is only ordered by parent > child, so this checks every earthquake: O(n)
	vector<Earthquake> searchByMagnitude(double magnitude) const;

	// Returns all earthquakes with magnitude in [minMag, maxMag] (in heap order, not sorted).
	// A heap is only ordered by parent > child, so this checks every earthquake: O(n)
	vector<Earthquake> rangeQueryByMagnitude(double minMag, double maxMag) const;

	// Removes the earthquake with this ID; returns false if it was not found.
	// O(n) to find it (a heap is not sorted by ID), then O(log n) to fix the heap
	bool removeById(const string& id);

	// Returns the top k highest-magnitude earthquakes, largest first.
	// Does not copy or change the heap (O(k log k)).
	vector<Earthquake> getTopKMagnitudes(int k) const;
};

#endif
