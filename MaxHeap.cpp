#include "MaxHeap.h"

// moves the node at index i up while it is larger than its parent (upheap)
void MaxHeap::heapifyUp(int i) {
	while (i > 0) {
		int parent = (i - 1) / 2;
		if (heap[i].magnitude <= heap[parent].magnitude) {
			break;
		}
		swap(heap[i], heap[parent]);
		i = parent;
	}
}

// moves the node at index i down while one of its children is larger (downheap)
void MaxHeap::heapifyDown(int i) {
	int size = static_cast<int>(heap.size());
	while (true) {
		int left = 2 * i + 1;
		int right = 2 * i + 2;
		int largest = i;

		if (left < size && heap[left].magnitude > heap[largest].magnitude) {
			largest = left;
		}
		if (right < size && heap[right].magnitude > heap[largest].magnitude) {
			largest = right;
		}
		if (largest == i) {
			break;
		}
		swap(heap[i], heap[largest]);
		i = largest;
	}
}

// Adds the earthquake at the end, then moves it up to its correct spot
void MaxHeap::insertEarthquake(const Earthquake& earthquake) {
	heap.push_back(earthquake);
	heapifyUp(static_cast<int>(heap.size()) - 1);
}

int MaxHeap::getSize() const {
	return static_cast<int>(heap.size());
}

bool MaxHeap::isEmpty() const {
	return heap.empty();
}

Earthquake MaxHeap::peekMax() const {
	return heap[0];
}

// gets the root, moves the last node to the root, then moves it down
Earthquake MaxHeap::extractMax() {
	Earthquake top = heap[0];
	heap[0] = heap.back();
	heap.pop_back();
	if (!heap.empty()) {
		heapifyDown(0);
	}
	return top;
}

// checks every earthquake in the vector for a matching id
const Earthquake* MaxHeap::searchById(const string& id) const {
	for (const Earthquake& eq : heap) {
		if (eq.id == id) {
			return &eq;
		}
	}
	return nullptr;
}

// checks every earthquake and keeps the ones with this exact magnitude
vector<Earthquake> MaxHeap::searchByMagnitude(double magnitude) const {
	vector<Earthquake> results;
	for (const Earthquake& eq : heap) {
		if (eq.magnitude == magnitude) {
			results.push_back(eq);
		}
	}
	return results;
}

// checks every earthquake and keeps the ones inside the range
vector<Earthquake> MaxHeap::rangeQueryByMagnitude(double minMag, double maxMag) const {
	vector<Earthquake> results;
	for (const Earthquake& eq : heap) {
		if (eq.magnitude >= minMag && eq.magnitude <= maxMag) {
			results.push_back(eq);
		}
	}
	return results;
}

// moves the last node into the removed node's spot, then moves it up or down
// (only one of heapifyUp / heapifyDown will actually move it)
bool MaxHeap::removeById(const string& id) {
	for (int i = 0; i < static_cast<int>(heap.size()); i++) {
		if (heap[i].id == id) {
			heap[i] = heap.back();
			heap.pop_back();
			if (i < static_cast<int>(heap.size())) {
				heapifyUp(i);
				heapifyDown(i);
			}
			return true;
		}
	}
	return false;
}

// finds the top k without copying or changing the heap.
// the largest is the root; after taking a node, only its two children
// can be next, so we keep a small "candidates" heap of (magnitude, index)
// pairs and always take the largest one. O(k log k)
vector<Earthquake> MaxHeap::getTopKMagnitudes(int k) const {
	vector<Earthquake> results;
	if (heap.empty() || k <= 0) {
		return results;
	}

	priority_queue<pair<double, int>> candidates;
	candidates.push({heap[0].magnitude, 0});

	int size = static_cast<int>(heap.size());
	while (k > 0 && !candidates.empty()) {
		int i = candidates.top().second;
		candidates.pop();
		results.push_back(heap[i]);
		k--;

		int left = 2 * i + 1;
		int right = 2 * i + 2;
		if (left < size) {
			candidates.push({heap[left].magnitude, left});
		}
		if (right < size) {
			candidates.push({heap[right].magnitude, right});
		}
	}
	return results;
}
