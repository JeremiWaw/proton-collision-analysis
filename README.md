# Proton–proton collision simulation and analysis

A C++17 data processing pipeline for simulating proton–proton collisions at a center-of-mass energy of 13.6 TeV with PYTHIA 8 and analyzing final-state particles using ROOT 6.

| Simulated events | Final-state particle records | Histograms |
| ---: | ---: | ---: |
| 100,000 | 23,927,596 | 32 |

## Pipeline

```mermaid
flowchart LR
 A["Event generation: PYTHIA 8"] -->|events.csv| B["Data analysis: ROOT 6"]
 B -->|analysis.root| C["Visualization: ROOT"]
 C --> D["PNG and PDF plots"]
```

- `generator.cpp` generates 100,000 successful events and exports final-state particle data to CSV.
- `analizator.cpp` processes the CSV line by line, accumulates per-event particle counts and produces 32 histograms.
- `draw_plots.C` exports each histogram as PNG and PDF.
- `Makefile` builds both C++ executables.

The analysis covers charged particles, positive and negative pions and kaons, protons, antiprotons and all final-state particles, including neutral particles.

## Results

The sample contains 23,927,596 final-state particles, including 11,426,670 charged particles.

[Full presentation with methodology, results and all 32 histograms (PDF, in Polish)](Symulacja_i_analiza_zderzen_pp_13.6_TeV.pdf).

## Example plots

Both plots show charged particles from the simulated sample, using logarithmic Y axes.

| Transverse momentum | Multiplicity per event |
| --- | --- |
| ![Charged-particle transverse momentum histogram](docs/plots/transverse-momentum.png) | ![Charged-particle multiplicity histogram](docs/plots/multiplicity.png) |

Original plots extracted from the project presentation.

## Requirements

- C++17-compatible compiler (e.g. GCC)
- PYTHIA 8 (version 8.312 used)
- ROOT 6 (version 6.40.04 used)

Ensure that `pythia8-config`, `root-config` and `root` are available in your terminal and shared libraries can be loaded. Depending on the ROOT installation, sourcing `thisroot.sh` may be necessary.

## Build and run

```bash
make
./generator
./analizator
root -l -b -q draw_plots.C
```

The Makefile uses C++17, `-Wall -Wextra` and flags supplied by the configuration tools. Individual targets are available via `make generator` and `make analizator`. Use `make clean` to remove only the executables.

Alternatively, compile manually:

```bash
g++ -std=c++17 -Wall -Wextra $(pythia8-config --cxxflags) generator.cpp $(pythia8-config --libs) -o generator
g++ -std=c++17 -Wall -Wextra $(root-config --cflags) analizator.cpp $(root-config --libs) -o analizator
```

### Outputs

| File | Contents |
| --- | --- |
| `events.csv` | Intermediate dataset: event, id, charge, pt, eta, phi |
| `analysis.root` | 32 ROOT histograms |
| `h*.png`, `h*.pdf` | Individual histogram plots |

The large intermediate CSV can be regenerated locally. To reproduce only the plots, use the supplied `analysis.root` file and run the plotting macro.

## Simulation configuration

| Parameter | Value |
| --- | --- |
| Collision system | Proton–proton |
| Center-of-mass energy | 13.6 TeV (`Beams:eCM = 13600`, in GeV) |
| Successful events | 100,000 |
| Process | `SoftQCD:nonDiffractive = on` |
| Random seed | 12345 |
| Particle selection | Final-state particles (`isFinal()`) |

The process models non-diffractive inelastic events, not the full inelastic sample. A fixed seed supports reproducibility with the same software version and configuration.

## Histogram methodology

Four histograms are produced for each of eight particle categories.

| Observable | Prefix | Bins | Range |
| --- | --- | ---: | --- |
| Multiplicity per event | `hN_` | 400 | 0–400 |
| Transverse momentum | `hPt_` | 100 | 0–10 GeV/c |
| Pseudorapidity | `hEta_` | 100 | −5 to 5 |
| Absolute azimuthal angle | `hPhi_` | 64 | 0–π |

Category suffixes: `ch` (charged), `pip` (positive pions), `pim` (negative pions), `Kp` (positive kaons), `Km` (negative kaons), `p` (protons), `pbar` (antiprotons), `all` (all final-state particles).

The azimuthal angle is folded into 0–π using its absolute value. Histograms contain raw counts, without normalization. Transverse momentum and multiplicity plots use logarithmic Y axes; the bin contents themselves are not log-transformed.

## Limitations

- 17,100 events (17.1%) have a final-state multiplicity of at least 400 and fall into the overflow bin of `hN_all`.
- 24.63% of all final-state particles (25.63% of charged particles) have pseudorapidity outside −5 to 5.
- ROOT underflow and overflow bins are not displayed by default.
- Transverse momentum histograms do not apply an additional pseudorapidity selection.
- Results describe the selected non-diffractive process rather than the full inelastic collision sample.
