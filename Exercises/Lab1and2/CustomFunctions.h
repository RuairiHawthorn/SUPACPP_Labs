#pragma once // Tell the compiler to include this header file only once

// Include necessary libraries
#include <string>
#include <vector>

// Function declarations
std::vector<std::vector<float>> readData(const std::string& fileName);
void outputData(const std::vector<std::vector<float>>& data, int nRows = -1);
std::vector<float> calcMagnitudes(const std::vector<std::vector<float>>& data);
std::string fitFunction(const std::vector<std::vector<float>>& data);