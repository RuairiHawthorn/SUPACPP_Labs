// CustomFunctions.h
// Author: Ruairi Hawthorn
// Date: 23/11/2026

#pragma once // Tell the compiler to include this header file only once

// Include necessary libraries
#include <string>
#include <vector>

// Function declarations
std::vector<std::vector<float>> readData(const std::string& fileName);
void outputData(const std::vector<std::vector<float>>& data, int nRows = -1);
void outputData(const std::vector<float>& values, const std::string& label);
void outputData(const std::string& fitResult);
void saveData(const std::vector<std::vector<float>>& data, int nRows = -1);
void saveData(const std::vector<float>& values, const std::string& label);
void saveData(const std::string& fitResult);
std::vector<float> calcMagnitudes(const std::vector<std::vector<float>>& data);
double calcChi2NDOF(const std::vector<std::vector<float>>& data,
                    const std::vector<std::vector<float>>& errors,
                    double p, double q);
std::string fitFunction(const std::vector<std::vector<float>>& data,
                        const std::vector<std::vector<float>>& errors);
double power(double base, int exponent);
std::vector<float> calcPowers(const std::vector<std::vector<float>>& data);
