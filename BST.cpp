// Implementation of the Binary Search Tree

#include "BST.h"
#include <algorithm>

using namespace std;

// constructor
BST::BST() {
	root = nullptr;
	count = 0;
}

// destructor
BST::~BST() {
	destroy(root);
}

// deletes every node in the subtree starting at node (must use delete because we used new to allocate)
void BST::destroy(Node* node) {
	if (node != nullptr) { // recursively deletes node on each side then itself
		destroy(node->left);  
		destroy(node->right); 
		delete node;          
	}
}

bool BST::lessThan(const Earthquake& a, const Earthquake& b) {
	if (a.magnitude != b.magnitude) return a.magnitude < b.magnitude;
	return a.id < b.id;
}

// insert

void BST::insertEarthquake(const Earthquake& newEarthquake) {
	root = insert(root, newEarthquake);
}

BST::Node* BST::insert(Node* node, const Earthquake& newEarthquake) {
	if (node == nullptr) {
		count++;
		return new Node(newEarthquake);
	}

	if (lessThan(newEarthquake, node->data)) {
		node->left = insert(node->left, newEarthquake);
	}
	else if (lessThan(node->data, newEarthquake)) {
		node->right = insert(node->right, newEarthquake);
	}
	// else: duplicate, ignore

	return node;
}

int BST::getSize() const {
	return count;
}

int BST::getHeight() const {
	return height(root);
}

int BST::height(Node* node) const {
	if (node == nullptr) return 0;
	return 1 + max(height(node->left), height(node->right));
}

// search
const Earthquake* BST::search(double magnitude, const string& id) const {
	Node* found = search(root, magnitude, id);
	return found ? &found->data : nullptr;
}

BST::Node* BST::search(Node* node, double magnitude, const string& id) const {
	Earthquake key;
	key.magnitude = magnitude;
	key.id = id;

	while (node != nullptr) {
		if (lessThan(key, node->data)) node = node->left;
		else if (lessThan(node->data, key)) node = node->right;
		else return node;
	}
	return nullptr;
}

const Earthquake* BST::searchById(const string& id) const {
	return searchById(root, id);
}

const Earthquake* BST::searchById(Node* node, const string& id) const {
	if (node == nullptr) return nullptr;
	if (node->data.id == id) return &node->data;

	const Earthquake* found = searchById(node->left, id);
	if (found) return found;
	return searchById(node->right, id);
}

// range query 

vector<Earthquake> BST::rangeQueryByMagnitude(double minMag, double maxMag) const {
	vector<Earthquake> results;
	rangeQuery(root, minMag, maxMag, results);
	return results;
}

void BST::rangeQuery(Node* node, double minMag, double maxMag, vector<Earthquake>& out) const {
	if (node == nullptr) return;

	double mag = node->data.magnitude;

	// Only go left if smaller values could still be in range
	if (mag >= minMag) {
		rangeQuery(node->left, minMag, maxMag, out);
	}
	if (mag >= minMag && mag <= maxMag) {
		out.push_back(node->data);
	}
	// Only go right if larger values could still be in range
	if (mag <= maxMag) {
		rangeQuery(node->right, minMag, maxMag, out);
	}
}

// top k 
vector<Earthquake> BST::getTopKMagnitudes(int k) const {
	vector<Earthquake> results;
	if (k > 0) {
		topK(root, k, results);
	}
	return results;
}

// reverse in-order traversal (right, node, left) visits largest first
void BST::topK(Node* node, int k, vector<Earthquake>& out) const {
	if (node == nullptr || (int)out.size() >= k) {
		return;
	}
	topK(node->right, k, out);
	if ((int)out.size() < k) {
		out.push_back(node->data);
	}
	topK(node->left, k, out);
}

// in-order

vector<Earthquake> BST::inOrder() const {
	vector<Earthquake> results;
	inOrder(root, results);
	return results;
}

void BST::inOrder(Node* node, vector<Earthquake>& out) const {
	if (node == nullptr) return;
	inOrder(node->left, out);
	out.push_back(node->data);
	inOrder(node->right, out);
}
