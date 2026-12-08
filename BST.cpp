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

// remove

bool BST::removeEarthquake(double magnitude, const string& id) {
	Earthquake key;
	key.magnitude = magnitude;
	key.id = id;

	bool removed = false;
	root = remove(root, key, removed);
	return removed;
}

// leftmost (smallest) node in a subtree
BST::Node* BST::minNode(Node* node) const {
	while (node->left != nullptr) {
		node = node->left;
	}
	return node;
}

BST::Node* BST::remove(Node* node, const Earthquake& key, bool& removed) {
	if (node == nullptr) {
		return nullptr; // not found
	}

	if (lessThan(key, node->data)) {
		node->left = remove(node->left, key, removed);
	}
	else if (lessThan(node->data, key)) {
		node->right = remove(node->right, key, removed);
	}
	else if (node->left == nullptr || node->right == nullptr) {
		// found it with 0 or 1 children: replace the node with its child
		Node* child = (node->left != nullptr) ? node->left : node->right;
		delete node;
		count--;
		removed = true;
		return child;
	}
	else {
		// found it with 2 children: copy the next-larger earthquake into this node,
		// then delete that earthquake's old node from the right subtree
		node->data = minNode(node->right)->data;
		node->right = remove(node->right, node->data, removed);
	}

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

// search by magnitude

vector<Earthquake> BST::searchByMagnitude(double magnitude) const {
	vector<Earthquake> results;
	searchByMagnitude(root, magnitude, results);
	return results;
}

void BST::searchByMagnitude(Node* node, double magnitude, vector<Earthquake>& out) const {
	if (node == nullptr) return;

	if (magnitude < node->data.magnitude) {
		searchByMagnitude(node->left, magnitude, out);   // all matches are on the left
	}
	else if (magnitude > node->data.magnitude) {
		searchByMagnitude(node->right, magnitude, out);  // all matches are on the right
	}
	else {
		// match: ties are ordered by id, so other matches can be on either side
		searchByMagnitude(node->left, magnitude, out);
		out.push_back(node->data);
		searchByMagnitude(node->right, magnitude, out);
	}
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
