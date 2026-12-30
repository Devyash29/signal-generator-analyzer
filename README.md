# Signal Generator and Analyzer

A C++ program that generates sine, cosine and complex IQ signals, measures them and exports the samples to CSV. A Python script plots the result.

## Features

- User-defined amplitude, frequency, sampling rate and number of samples
- Mean, peak and RMS of the sine signal
- Average power of the IQ signal
- Frequency estimation using zero crossings
- CSV export (`n, t, I, Q`)
- Plots of the I/Q waveforms and the IQ constellation

## Project Structure

```text
signal-generator-analyzer/
├── src/
│   ├── main.cpp
│   └── signal_plot.py
├── results/
│   └── iq_plot.png
├── .gitignore
└── README.md
```

## Build and Run

You need a C++17 compiler and Python 3. Run these from the project root:

```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp -o signal_analyzer
./signal_analyzer

python3 -m venv .venv
source .venv/bin/activate
python -m pip install matplotlib
python src/signal_plot.py
```

## Result

![IQ Signal Visualization](results/iq_plot.png)

Example input: A = 10, f = 5 Hz, fs = 100 Hz, N = 20

## Known Limitations

- The frequency estimate can be off for short signals.
- Entering `1e3` as the number of samples is read as 1.

## Future Improvements

- Add Gaussian noise
- Interpolate zero crossings
- FFT-based frequency analysis

---

Project 1 of a series of DSP tools I'm building to learn C++.