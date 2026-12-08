//Implementations of insertEarthquake and getSize functions

#include "EarthquakeArray.h"
#include <iostream>
#include <algorithm>

using namespace std;

void EarthquakeArray::insertEarthquake(const Earthquake& earthquake) {
	earthquakes.push_back(earthquake);
}

int EarthquakeArray::getSize() const {
	return earthquakes.size();
}
// Searches for an earthquake by its unique USGS ID (returns nullptr if not found)
const Earthquake* EarthquakeArray::searchById(const string& id) const {
    for (const auto& eq : earthquakes) {
        if (eq.id == id) {
            return &eq;
        }
    }
    return nullptr;
}

// Returns all earthquakes with exactly this magnitude
vector<Earthquake> EarthquakeArray::searchByMagnitude(double magnitude) const {
    vector<Earthquake> results;
    for (const auto& eq : earthquakes) {
        if (eq.magnitude == magnitude) {
            results.push_back(eq);
        }
    }
    return results;
}

// Returns all earthquakes with magnitude in [minMag, maxMag]
vector<Earthquake> EarthquakeArray::rangeQueryByMagnitude(double minMag, double maxMag) const {
    vector<Earthquake> results;
    for (const auto& eq : earthquakes) {
        if (eq.magnitude >= minMag && eq.magnitude <= maxMag) {
            results.push_back(eq);
        }
    }
    return results;
}

// Returns the top k highest-magnitude earthquakes
vector<Earthquake> EarthquakeArray::getTopKMagnitudes(int k) const {
    if (k <= 0 || earthquakes.empty()) {
        return {};
    }

    vector<Earthquake> sortedCopy = earthquakes;
    sort(sortedCopy.begin(), sortedCopy.end(), [](const Earthquake& a, const Earthquake& b) {
        return a.magnitude > b.magnitude;
    });

    int count = min(k, static_cast<int>(sortedCopy.size()));
    return vector<Earthquake>(sortedCopy.begin(), sortedCopy.begin() + count);
}

// Removes the earthquake with this ID (everything after it shifts left by one)
bool EarthquakeArray::removeById(const string& id) {
    for (size_t i = 0; i < earthquakes.size(); ++i) {
        if (earthquakes[i].id == id) {
            earthquakes.erase(earthquakes.begin() + i);
            return true;
        }
    }
    return false;
}