//Implementations of insertEarthquake and getSize functions

#include "EarthquakeArray.h"
#include <iostream>

using namespace std;

void EarthquakeArray::insertEarthquake(const Earthquake& earthquake) {
	earthquakes.push_back(earthquake);
}

int EarthquakeArray::getSize() const {
	return earthquakes.size();
}
