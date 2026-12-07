#include "AVLTree.h"
#include <algorithm>

using namespace std;

// check for node existence in both since it can be null, so retur 0
int AVLTree::nodeHeight(Node* node) const {
	return node ? node->height : 0;
}
int AVLTree::balanceFactor(Node* node) const {
	return node ? nodeHeight(node->left) - nodeHeight(node->right) : 0;
}

void AVLTree::updateHeight(Node* node) {
	node->height = 1 + max(nodeHeight(node->left), nodeHeight(node->right));
}

AVLTree::Node* AVLTree::rotateRight(Node* y) {
	Node* x = y->left;
	y->left = x->right;
	x->right = y;
	updateHeight(y);
	updateHeight(x);
	return x;
}

AVLTree::Node* AVLTree::rotateLeft(Node* x) {
	Node* y = x->right;
	x->right = y->left;
	y->left = x;
	updateHeight(x);
	updateHeight(y);
	return y;
}

AVLTree::Node* AVLTree::rebalance(Node* node) {
	updateHeight(node);
	int balance = balanceFactor(node);

	// left heavy
	if (balance > 1) {
		if (balanceFactor(node->left) < 0) {
			node->left = rotateLeft(node->left);   // left-right case
		}
		return rotateRight(node);                  // left-left case
	}
	// right heavy
	if (balance < -1) {
		if (balanceFactor(node->right) > 0) {
			node->right = rotateRight(node->right); // right-left case
		}
		return rotateLeft(node);                    // right-right case
	}
	return node;
}

AVLTree::Node* AVLTree::insert(Node* node, const Earthquake& newEarthquake) {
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
	else {
		return node;
	}

	//fix the height and rotate if this node became unbalanced
	return rebalance(node);
}

// same as BST::remove, but rebalances every node on the way back up
AVLTree::Node* AVLTree::remove(Node* node, const Earthquake& key, bool& removed) {
	if (node == nullptr) {
		return nullptr;
	}

	if (lessThan(key, node->data)) {
		node->left = remove(node->left, key, removed);
	}
	else if (lessThan(node->data, key)) {
		node->right = remove(node->right, key, removed);
	}
	else if (node->left == nullptr || node->right == nullptr) {
		Node* child = (node->left != nullptr) ? node->left : node->right;
		delete node;
		count--;
		removed = true;
		return child; // child subtree is already balanced
	}
	else {
		node->data = minNode(node->right)->data;
		node->right = remove(node->right, node->data, removed);
	}

	return rebalance(node);
}
