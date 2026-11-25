#include "CustomFunctions.h" // Include CustomFunction class header
// CustomFunction inherits from FiniteFunction, so this is pulled in by that also

#include <vector>
#include <fstream>
#include <string>

using namespace std;

int main(){

    // Construct instance of FiniteFunction class
    FiniteFunction testFunction; // Use default parameters
    testFunction.setRangeMin(-10); // Set min range
    testFunction.setRangeMax(10); // Set max range

    string inputFile = "Outputs/data/MysteryData11110.txt"; // Set input file path
    ifstream data_file; // Define data file
    vector<double> dataPoints; // Define data points vector
    data_file.open(inputFile); // Open data file

    // Check file was opened correctly
    if (!data_file.is_open()) {

        // If not opened correctly - exit program
        cout << "Error opening file: " << inputFile << endl;
        return -1;

    } else {

        // If opened correctly - loop over values in data file
        string value;
        while (getline(data_file, value)){

            dataPoints.push_back(stod(value)); // Push values to data points vector

        }

    }

    data_file.close(); // Close data file

    testFunction.plotData(dataPoints, 100); // Plot supplied data
    testFunction.plotFunction(); // Plot default function
    testFunction.printInfo(); // Print function info

    // Construct instance of NormalFunction class
    NormalFunction normFunction(-10.0, 10.0, "NormalFunction", -2.0, 0.9); // Set parameters (mu, sigma)

    normFunction.plotData(dataPoints, 100); // Plot supplied data
    normFunction.plotFunction(); // Plot normal function
    normFunction.printInfo(); // Print normal function info

    // Construct instance of CauchyLorentzFunction class
    CauchyLorentzFunction cauchyFunction(-10.0, 10.0, "CauchyLorentzFunction", -2.0, 0.7); // Set parameters (x0, gamma)

    cauchyFunction.plotData(dataPoints, 100); // Plot supplied data
    cauchyFunction.plotFunction(); // Plot Cauchy-Lorentz function
    cauchyFunction.printInfo(); // Print Cauchy-Lorentz function info

    // Construct instance of CrystalBallFunction class
    CrystalBallFunction crystalFunction(-10.0, 10.0, "CrystalBallFunction", -2.0, 0.9, 2.1, 1.1); // Set parameters (xbar, sigma, alpha, n)

    crystalFunction.plotData(dataPoints, 100); // Plot supplied data
    crystalFunction.plotFunction(); // Plot Crystal Ball function
    crystalFunction.printInfo(); // Print Crystal Ball function info

    

    return 0;
}