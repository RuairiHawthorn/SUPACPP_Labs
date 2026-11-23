// CustomFunctions.cxx
// Author: Ruairi Hawthorn
// Date: 23/11/2026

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

// Output values to console
void outputData(const vector<float>& values, const string& label) {

    for (const auto& value : values) { // Loop over each value
            
        cout << label << ": " << value << endl; // Print value to console
        
    }

}

// Output fit result to console
void outputData(const string& fitResult) {

    cout << "Fitting result: " << fitResult << endl; // Print fitting result to console

}

// Write data to output file, with optional parameter for number of rows to write
void saveData(const vector<vector<float>>& data, int nRows) {

    int dataSize = static_cast<int>(data.size()); // Get the number of rows in data

    if (nRows < 0) { // If nRows not specified or less than 0, output all rows of data
        
        nRows = dataSize; // Set nRows to the number of rows in data

    } else if (nRows > dataSize) { // Check if nRows is greater than the number of rows in data
        
        nRows = 5; // Set nRows to 5

    }

    ofstream outputFile("Outputs/data.txt"); // Open output file for writing
    outputFile << "x,y" << endl; // Write header line to output file

    for (int row = 0; row < nRows; ++row) { // Loop over each row of data

        outputFile << data[row][0] << "," << data[row][1] << endl; // Write data to output file

    }

    outputFile.close(); // Close output file
    cout << "Saved data to Outputs/data.txt" << endl; // Print message to console

}

// Write values to output file
void saveData(const vector<float>& values, const string& label) {

    string outputName = "Outputs/" + label + ".txt"; // Define output file name from label
    ofstream outputFile(outputName); // Open output file for writing

    for (const auto& value : values) { // Loop over each value
            
        outputFile << value << endl; // Write value to output file
        
    }

    outputFile.close(); // Close output file
    cout << "Saved values to " << outputName << endl; // Print message to console

}

// Write fit result to output file
void saveData(const string& fitResult) {

    ofstream outputFile("Outputs/fit.txt"); // Open output file for writing
    outputFile << fitResult << endl; // Write fitting result to output file
    outputFile.close(); // Close output file
    cout << "Saved fitting result to Outputs/fit.txt" << endl; // Print message to console

}

// Calculate magnitudes of data points and return them as a vector of floats
vector<float> calcMagnitudes(const vector<vector<float>>& data) {

    vector<float> magnitudes; // Vector to store magnitudes of data points

    // Loop over each row of data and calculate the magnitude
    for (const auto& row : data) {

        float magnitude = sqrt(row[0] * row[0] + row[1] * row[1]); // Calculate magnitude
        magnitudes.push_back(magnitude); // Push magnitude to magnitudes vector

    }

    return magnitudes; // Return the vector of magnitudes

}

// Calculate chi-squared per degree of freedom for the fit y = px + q
double calcChi2NDOF(const vector<vector<float>>& data, const vector<vector<float>>& errors,
                    double p, double q) {

    double chi2 = 0.0; // Running total of chi-squared

    // Loop over each data point and add its contribution to chi-squared
    for (size_t i = 0; i < data.size(); ++i) {

        double x = data[i][0];          // x value
        double y = data[i][1];          // Observed y value
        double sigmaY = errors[i][1];   // Expected error on y
        double expected = p * x + q;    // y predicted by the fit

        chi2 += pow(y - expected, 2) / pow(sigmaY, 2); // Add this point's contribution

    }

    int NDOF = static_cast<int>(data.size()) - 2; // Degrees of freedom (N points minus 2 fit parameters)

    return chi2 / NDOF; // Return chi-squared per degree of freedom

}

// Fit a linear function to the data and return the fit equation as a string
string fitFunction(const vector<vector<float>>& data, const vector<vector<float>>& errors) {

    double N = data.size(); // Number of data points
    double sumX = 0.0, sumY = 0.0, sumXY = 0.0, sumX2 = 0.0; // Sums needed for least squares

    // Loop over each row of data and calculate the sums
    for (const auto& row : data) {

        double x = row[0]; // x value
        double y = row[1]; // y value
        sumX += x; // Sum of x
        sumY += y; // Sum of y
        sumXY += x * y; // Sum of x*y
        sumX2 += x * x; // Sum of x^2

    }

    double denominator = N * sumX2 - sumX * sumX; // Shared denominator of p and q
    double p = (N * sumXY - sumX * sumY) / denominator; // Gradient
    double q = (sumX2 * sumY - sumXY * sumX) / denominator; // Intercept

    double chi2NDOF = calcChi2NDOF(data, errors, p, q); // Calculate chi-squared per degree of freedom

    // Build the fit equation as a string "y = mx+c" and the chi-squared per degree of freedom
    string sign = (q < 0) ? "-" : "+"; // Show the sign of q properly
    string fit = "y = " + to_string(p) + "x" + sign + to_string(fabs(q))
               + "\nchi2/NDOF = " + to_string(chi2NDOF); // Join the pieces into one string

    return fit; // Return the fit equation as a string

}

// Calculate base raised to the power of exponent using recursion
double power(double base, int exponent) {

    if (exponent == 0) { // Any number to the power of 0 is 1

        return 1.0;

    } else if (exponent < 0) { // Negative exponent means reciprocal

        return 1.0 / power(base, -exponent);

    } else { // Positive exponent

        return base * power(base, exponent - 1); // Recursive call to calculate base^exponent

    }

}

// Calculate x^y for each data point and return them as a vector of floats
vector<float> calcPowers(const vector<vector<float>>& data) {

    vector<float> powers; // Vector to store x^y for each data point

    for (const auto& row : data) {

        double x = row[0]; // x value
        int y = static_cast<int>(lround(row[1])); // Round y to the nearest whole number

        powers.push_back(static_cast<float>(power(x, y))); // Push x^y to powers vector

    }

    return powers; // Return the vector of x^y values

}