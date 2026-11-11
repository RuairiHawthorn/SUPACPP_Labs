#include "CustomFunctions.h" // Include custom functions header file

// Include necessary libraries
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>

using namespace std; // Use the standard namespace

// Read data from a file and return it as a 2D vector of floats
vector<vector<float>> readData(const string& fileName) {

    ifstream inputFile(fileName); // Open input file

    vector<vector<float>> data; // 2D vector to store float data
    string line; // Variable to store each line of the input file
    getline(inputFile, line); // Read and discard header line

    // Loop over each line of input file and add x and y values to data vector
    while (getline(inputFile, line)) {

        float x = stof(line.substr(0, line.find(','))); // Get x value from before comma
        float y = stof(line.substr(line.find(',') + 1)); // Get y value from after comma
        data.push_back({x, y}); // Push x and y values as new row to data vector

    }

    inputFile.close(); // Close input file

    return data; // Return the 2D vector of float data

}

// Output data to console, with optional parameter for number of rows to output
void outputData(const vector<vector<float>>& data, int nRows) {

    int dataSize = static_cast<int>(data.size()); // Get the number of rows in data

    if (nRows < 0) { // If nRows not specified or less than 0, output all rows of data
        
        cout << "Outputting all rows of data:" << endl; // Print message to console
        nRows = dataSize; // Set nRows to the number of rows in data

    } else if (nRows > dataSize) { // Check if nRows is greater than the number of rows in data
        
        cout << "Error: nRows is greater than the number of rows in data." << endl; // Print error message to console
        cout << "Outputting first 5 rows of data instead:" << endl; // Print message to console
        nRows = 5; // Set nRows to 5

    } else { // If nRows is valid, output the specified number of rows of data

        cout << "Outputting first " << nRows << " rows of data:" << endl; // Print message to console
    
    }

    // Loop over each row of data and print x and y values to console
    for (int row = 0; row < nRows; ++row) {

        cout << "x: " << data[row][0] << ", y: " << data[row][1] << endl; // Print x and y values to console
    
    }

}

vector<float> calcMagnitudes(const vector<vector<float>>& data) {

    vector<float> magnitudes; // Vector to store magnitudes of data points

    // Loop over each row of data and calculate the magnitude
    for (const auto& row : data) {

        float magnitude = sqrt(row[0] * row[0] + row[1] * row[1]); // Calculate magnitude
        magnitudes.push_back(magnitude); // Push magnitude to magnitudes vector

    }

    return magnitudes; // Return the vector of magnitudes

}

string fitFunction(const vector<vector<float>>& data) {

    double N = data.size(); // Number of data points
    double sumX = 0.0, sumY = 0.0, sumXY = 0.0, sumX2 = 0.0; // Sums needed for least squares (double to limit rounding error)

    // Loop over each row of data and accumulate the sums
    for (const auto& row : data) {

        double x = row[0]; // x value
        double y = row[1]; // y value
        sumX += x; // Sum of x
        sumY += y; // Sum of y
        sumXY += x * y; // Sum of x*y
        sumX2 += x * x; // Sum of x^2

    }

    double denominator = N * sumX2 - sumX * sumX; // Shared denominator of p and q

    // Denominator is zero if there are fewer than 2 points or all x values are identical
    if (denominator == 0.0) {

        return "Fit failed: cannot fit a straight line to this data.";

    }

    double p = (N * sumXY - sumX * sumY) / denominator; // Gradient
    double q = (sumX2 * sumY - sumXY * sumX) / denominator; // Intercept

    // Build the fit equation as a string "y = mx+c"
    string sign = (q < 0) ? "-" : "+"; // Show the sign of q properly
    string fit = "y = " + to_string(p) + "x" + sign + to_string(fabs(q)); // Join the pieces into one string

    return fit; // Return the fit equation as a string

}