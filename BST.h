#pragma once
// BST that stores Earthquake records
// ordering key: magnitude (ascending), ties broken by the unique USGS id
// every earthquake has a distinct position in the tree

#ifndef BST_H
#define BST_H

#include <iostream>
#include <vector>
#include "Earthquake.h"

using namespace std;

class BST {
protected:
	struct Node {
		Earthquake data;
		Node* left;
		Node* right;
		int height; // used by AVLTree; default leaf height of 1

		// constructor: creates a new leaf node holding one earthquake
		Node(const Earthquake& earthquake) {
			data = earthquake; // store a copy of the earthquake
			left = nullptr;    // no left child yet
			right = nullptr;   // no right child yet
			height = 1; 
		}
	};

	Node* root;
	int count;

	// returns true if a comes before b in tree order
	static bool lessThan(const Earthquake& a, const Earthquake& b);

	// recursive helpers (virtual insert so AVLTree can add rebalancing)
	virtual Node* insert(Node* node, const Earthquake& newEarthquake);
	// (virtual remove so AVLTree can rebalance after deleting too)
	virtual Node* remove(Node* node, const Earthquake& key, bool& removed);
	Node* minNode(Node* node) const;
	Node* search(Node* node, double magnitude, const string& id) const;
	const Earthquake* searchById(Node* node, const string& id) const;
	void searchByMagnitude(Node* node, double magnitude, vector<Earthquake>& out) const;
	void rangeQuery(Node* node, double minMag, double maxMag, vector<Earthquake>& out) const;
	void topK(Node* node, int k, vector<Earthquake>& out) const;
	void inOrder(Node* node, vector<Earthquake>& out) const;
	int height(Node* node) const;
	void destroy(Node* node);

public:
	BST();
	virtual ~BST();

	// no copying to prevent doubling
	BST(const BST&) = delete;
	BST& operator=(const BST&) = delete;

	// adds an earthquake, duplicates with the same magnitude and id are ignored
	void insertEarthquake(const Earthquake& newEarthquake);

	// removes the earthquake with this magnitude and id; returns false if not found, O(h)
	bool removeEarthquake(double magnitude, const string& id);

	// number of earthquakes stored
	int getSize() const;

	// height of the tree; empty tree = 0
	int getHeight() const;

	// o(log n) lookup using the tree key, returns nullptr if not found
	const Earthquake* search(double magnitude, const string& id) const;

	// lookup by id only - id is not the key, so this visits every node, O(n)
	const Earthquake* searchById(const string& id) const;

	// returns every earthquake with exactly this magnitude (sorted by id)
	// magnitude is the key, so only one path down the tree is followed, O(h + m)
	vector<Earthquake> searchByMagnitude(double magnitude) const;

	// returns all earthquakes with magnitude in [minMag, maxMag], sorted ascending
	vector<Earthquake> rangeQueryByMagnitude(double minMag, double maxMag) const;

	// returns the k highest-magnitude earthquakes, largest first
	vector<Earthquake> getTopKMagnitudes(int k) const;

	// returns every earthquake in sorted ascending magnitude order
	vector<Earthquake> inOrder() const;
};

#endif
