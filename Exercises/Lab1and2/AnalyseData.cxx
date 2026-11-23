// AnalyseData.cxx
// Author: Ruairi Hawthorn
// Date: 23/11/2026

#include "CustomFunctions.h" // Include custom functions header file

// Include necessary libraries
#include <iostream>
#include <string>

using namespace std; // Use the standard namespace

int main() {

    string fileName = "input2D_float.txt"; // Input file name
    auto fileData = readData(fileName); // Read data from input file into 2D vector

    while (true) { // Loop to allow user to run multiple functions

        cout << "Functions: (1) Output data, (2) Calculate magnitudes, (3) Fit data, (4) Calculate x^y" << endl; // Prompt user for function to run
        cout << "Enter the number of the function to run: "; // Prompt user for function to run
        string option; // Variable to store user input for option
        getline(cin, option); // Get user input for option

        if (option == "1") { // If user selects option 1

            cout << "Enter the number of rows to output (or press enter to output all rows): "; // Prompt user for number of rows to output
            string input; // Variable to store user input for number of rows
            getline(cin, input); // Get user input for number of rows to output

            if (input.empty()) { // If user presses enter without entering a number

                outputData(fileData); // Output all rows of data to console
                saveData(fileData); // Write all rows of data to output file

            } else { // If user makes an input

                int nRows = stoi(input); // Convert user input to integer
                outputData(fileData, nRows); // Output specified number of rows of data to console
                saveData(fileData, nRows); // Write specified number of rows of data to output file

            }

        } else if (option == "2") { // If user selects option 2

            auto magnitudes = calcMagnitudes(fileData); // Calculate magnitudes of data points
            outputData(magnitudes, "Magnitude"); // Output magnitudes to console
            saveData(magnitudes, "magnitudes"); // Write magnitudes to output file

        } else if (option == "3") { // If user selects option 3

            auto errorData = readData("error2D_float.txt"); // Read expected errors from input file into 2D vector
            auto fitResult = fitFunction(fileData, errorData); // Call fitting function
            outputData(fitResult); // Output fit result to console
            saveData(fitResult); // Write fit result to output file

        } else if (option == "4") { // If user selects option 4

            auto powers = calcPowers(fileData); // Calculate x^y for each data point
            outputData(powers, "x^y"); // Output x^y values to console
            saveData(powers, "powers"); // Write x^y values to output file

        } else { // If user selects an invalid option

            cout << "Invalid option selected." << endl; // Print error message to console

        }

        cout << "Do you want to run another function? (y/n): "; // Prompt user to run another function
        string runAgain; // Variable to store user input for running again
        getline(cin, runAgain); // Get user input for running again

        if (runAgain != "y") { // If user does not want to run another function

            break; // Exit the loop and end the program

        } 

    }

    return 0;

}