#pragma once
// self-balancing BST.
// Inherits all search / query functions from BST and only overrides insert so the tree is rebalanced with rotations after every insertion

#ifndef AVLTREE_H
#define AVLTREE_H

#include "BST.h"

class AVLTree : public BST {
protected:
	// override BST::insert to rebalance on the way back up
	Node* insert(Node* node, const Earthquake& newEarthquake) override;
	// override BST::remove to rebalance on the way back up
	Node* remove(Node* node, const Earthquake& key, bool& removed) override;

private:
	int nodeHeight(Node* node) const;      // O(1) for reading the stored height
	int balanceFactor(Node* node) const;   // height(left) - height(right)
	void updateHeight(Node* node);

	Node* rotateRight(Node* y);
	Node* rotateLeft(Node* x);
	Node* rebalance(Node* node);
};

#endif
