# Lab 3 & 4: FiniteFunctions

Identifies the distribution that `MysteryData11110.txt` was sampled from by plotting it against several normalised functions, then samples new pseudo-data from that function using the Metropolis algorithm.

The data follows a **Cauchy-Lorentz** distribution with $x_0 = -2$ and $\gamma = 0.7$.

## Files

`FiniteFunctions.h` / `FiniteFunctions.cxx`: Base class `FiniteFunction` (integration, plotting, and the Metropolis `sample` method)\
`CustomFunctions.h` / `CustomFunctions.cxx`: `NormalFunction`, `CauchyLorentzFunction` and `CrystalBallFunction`, which inherit from `FiniteFunction`\
`TestFiniteFunctions.cxx`: Plots the default function and each custom function against the mystery data\
`SampleFunctions.cxx`: Samples from the Cauchy-Lorentz function and plots it alongside the mystery data\
`Makefile`: Compiles both executables\
`Outputs/data/MysteryData11110.txt`: Mystery data used to identify the function\
`Outputs/png/`: Plots are saved here

## Compile

From this directory (`Exercises/Lab3and4`):

```bash
make
```

This builds `TestFiniteFunctions` and `SampleFunctions`, then removes the object files. Use `make cleantarget` to delete the executables.

## Run

```bash
./TestFiniteFunctions
./SampleFunctions
```

Run them from this directory, as the data file and `Outputs/` folder are found using relative paths. Each prints the range, parameters and integral of every function it constructs.

### TestFiniteFunctions

Plots each function (normalised over $-10 \le x \le 10$) alongside the mystery data:

| Function | Parameters | Output location |
|---|---|---|
| Default, $f(x) = \frac{1}{1+x^2}$ | - | `Outputs/png/DefaultFunction.png` |
| Normal | $\mu = -2$, $\sigma = 0.9$ | `Outputs/png/NormalFunction.png` |
| Cauchy-Lorentz | $x_0 = -2$, $\gamma = 0.7$ | `Outputs/png/CauchyLorentzFunction.png` |
| Crystal Ball | $\bar{x} = -2$, $\sigma = 0.9$, $\alpha = 2.1$, $n = 1.1$ | `Outputs/png/CrystalBallFunction.png` |

### SampleFunctions

Samples 100000 points (the same number as the mystery data) from the Cauchy-Lorentz function using the Metropolis algorithm, for several widths of the normal distribution used to propose new points. Each plot shows the function, the mystery data (black) and the sampled data (blue), and the acceptance rate is printed:

| Proposal width | Acceptance rate | Output location |
|---|---|---|
| 0.05 | 98% | `Outputs/png/CauchyLorentzSampledWidth0p05.png` |
| 0.5 | 82% | `Outputs/png/CauchyLorentzSampledWidth0p5.png` |
| 2 | 52% | `Outputs/png/CauchyLorentzSampledWidth2.png` |
| 20 | 9% | `Outputs/png/CauchyLorentzSampledWidth20.png` |

A width of 2 (about $3\gamma$) works best, with the sampled data matching both the function and the mystery data. With a width of 0.05 almost every step is accepted but the chain moves too slowly to explore the distribution, so the sampled data is lumpy and poorly reproduces the tails. With a width of 20 most proposals are rejected, so points repeat and the sampled data is noisier.

The random number generator uses a fixed seed (`12345`), so running the code again reproduces the same plots.
