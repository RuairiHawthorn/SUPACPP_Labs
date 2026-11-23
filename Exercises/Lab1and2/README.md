# Lab 1 & 2: AnalyseData

A command-line program that reads 2D data from `input2D_float.txt` and lets you output the data, calculate magnitudes, fit a straight line (with $\chi^2/N_{DOF}$), or calculate $x^y$ for each data point.

## Files

`AnalyseData.cxx`: Steering script (`main`) with the interactive menu\
`CustomFunctions.h` / `CustomFunctions.cxx`: Function declarations and definitions\
`input2D_float.txt`: Input data (x, y)\
`error2D_float.txt`: Expected errors on each data point\
`Outputs/`: Results are saved here

## Compile

From this directory (`Exercises/Lab1and2`):

```bash
g++ -o AnalyseData AnalyseData.cxx CustomFunctions.cxx
```

## Run

```bash
./AnalyseData
```

Run it from this directory, as the input files and `Outputs/` folder are found using relative paths.

Pick a function from the menu:

| Option | Function | Output location |
|---|---|---|
| 1 | Print the data (enter a number of rows, or press Enter for all) | `Outputs/data.txt` |
| 2 | Calculate the magnitude of each point | `Outputs/magnitudes.txt` |
| 3 | Least-squares fit `y = px + q` and $\chi^2/N_{DOF}$ | `Outputs/fit.txt` |
| 4 | Calculate $x^y$ (y rounded to the nearest integer) using recursion | `Outputs/powers.txt` |

After each function, enter `y` to run another or `n` to exit.
