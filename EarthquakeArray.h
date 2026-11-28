#pragma once
//.h file responsible for storing and managing earthquakes using a dynamic array

#ifndef EARTHQUAKEARRAY_H
#define EARTHQUAKEARRAY_H

#include<iostream>
#include<vector>
#include "Earthquake.h"

using namespace std;

class EarthquakeArray {
private:
	//Creates a dynamic array that stores Earthquake objects
	vector<Earthquake> earthquakes;

public:
	//insertEarthquake adds an earthquake to the array
	void insertEarthquake(const Earthquake& earthquakes);

	//getSize returns the number of earthquakes in the array 
	int getSize() const;
};

#endif
