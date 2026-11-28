#pragma once
#ifndef EARTHQUAKE_H
#define EARTHQUAKE_H

#include <iostream>

using namespace std;

struct Earthquake {
	string id;
	string time;
	double magnitude;
	string place;
};

#endif
