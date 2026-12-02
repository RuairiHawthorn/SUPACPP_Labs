#include "CustomFunctions.h" // Include CustomFunction class header
// CustomFunction inherits from FiniteFunction, so this is pulled in by that also

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int main(){

    // Function range and best-fit parameters found with TestFiniteFunctions
    const double rangeMin = -10.0;
    const double rangeMax = 10.0;
    const double x0 = -2.0;
    const double gamma = 0.7;

    const int nBins = 100; // Number of histogram bins for plotting
    const int nIntDiv = 10000; // Number of divisions for the integral

    // Read in the mystery data
    string inputFile = "Outputs/data/MysteryData11110.txt";
    ifstream data_file(inputFile);
    vector<double> dataPoints;

    if (!data_file.is_open()) {
        cout << "Error opening file: " << inputFile << endl;
        return -1;
    }

    string value;
    while (getline(data_file, value)){
        dataPoints.push_back(stod(value));
    }
    data_file.close();

    const int nSamples = dataPoints.size(); // Sample as many points as there are in the data
    cout << "Read " << nSamples << " data points from " << inputFile << endl;

    // Proposal widths to compare, with matching labels for output names
    vector<double> widths = {0.05, 0.5, 2.0, 20.0};
    vector<string> labels = {"0p05", "0p5", "2", "20"};

    for (size_t i = 0; i < widths.size(); i++){

        // Each function object writes its plot when it goes out of scope (end of this loop iteration)
        CauchyLorentzFunction cauchyFunction(rangeMin, rangeMax, "CauchyLorentzSampledWidth" + labels[i], x0, gamma);
        cauchyFunction.integral(nIntDiv); // Calculate the integral used to normalise the plot

        // Sample from the function using the Metropolis algorithm
        vector<double> samples = cauchyFunction.sample(nSamples, widths[i]);

        // Print information about the function and the sampling
        cout << "\nProposal width " << widths[i] << ":" << endl;
        cauchyFunction.printInfo();
        cout << "samples: " << samples.size() << ", acceptance rate: " << cauchyFunction.acceptanceRate() << endl;

        // Plot the function, the mystery data and the sampled data
        cauchyFunction.plotFunction();
        cauchyFunction.plotData(dataPoints, nBins); // Mystery data (black)
        cauchyFunction.plotData(samples, nBins, false); // Sampled data (blue)
    }

    return 0;
}
