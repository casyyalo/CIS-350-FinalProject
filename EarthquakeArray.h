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

	// Searches for an earthquake by its unique USGS ID (returns nullptr if not found)
    const Earthquake* searchById(const string& id) const;

    // Returns all earthquakes with exactly this magnitude (checks every earthquake, O(n))
    vector<Earthquake> searchByMagnitude(double magnitude) const;

    // Returns all earthquakes with magnitude in [minMag, maxMag]
    vector<Earthquake> rangeQueryByMagnitude(double minMag, double maxMag) const;

    // Returns the top k highest-magnitude earthquakes
    vector<Earthquake> getTopKMagnitudes(int k) const;

    // Removes the earthquake with this ID; returns false if it was not found (O(n))
    bool removeById(const string& id);
};

#endif
