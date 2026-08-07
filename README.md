# MFCC-CPP
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
![CMake](https://img.shields.io/badge/CMake-3.15+-brightgreen)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)
![Status](https://img.shields.io/badge/Status-Active-success)

A modern C++17 library for extracting **Mel-Frequency Cepstral Coefficients (MFCCs)** from speech and audio signals.

MFCC-CPP provides a complete and configurable implementation of the MFCC feature extraction pipeline, including audio preprocessing, framing, windowing, Fast Fourier Transform (FFT), Mel filter banks, Discrete Cosine Transform (DCT), cepstral liftering, Cepstral Mean Normalization (CMN), and the computation of Delta and Delta-Delta coefficients.

Designed with a modular architecture and modern C++ practices, the library is suitable for learning, research, and speech-processing applications. It can also serve as a foundation for speech recognition, speaker recognition, audio analysis, and other machine learning workflows that require MFCC features.

---

## Table of Contents

- [Features](#features)
- [MFCC Pipeline](#mfcc-pipeline)
- [Project Structure](#project-structure)
- [Requirements](#requirements)
- [Building the Project](#building-the-project)
- [Running the Example](#running-the-example)
- [Sample Output](#sample-output)
- [Configuration](#configuration)
- [Library Usage](#library-usage)
- [Future Improvements](#future-improvements)
- [License](#license)

---

## Features

- Complete MFCC extraction pipeline implemented from scratch in modern C++17.
- Reads 16-bit PCM mono WAV audio files.
- Configurable frame length and frame shift.
- Configurable number of Mel filter banks.
- Configurable number of MFCC coefficients.
- Supports both Hamming and Hann window functions.
- Radix-2 Cooley-Tukey Fast Fourier Transform (FFT).
- Triangular Mel filter bank implementation.
- Log Mel energy computation.
- Type-II Discrete Cosine Transform (DCT) with optional normalization.
- Cepstral liftering.
- Cepstral Mean Normalization (CMN).
- Delta and Delta-Delta feature computation.
- Exports MFCC coefficients to CSV format.
- Modular, reusable, and well-documented codebase.
- Built using CMake for cross-platform compilation.

---

## MFCC Pipeline

```mermaid
flowchart TD
    A[Input WAV File] --> B[Pre-emphasis]
    B --> C[Framing]
    C --> D[Windowing]
    D --> E[Fast Fourier Transform]
    E --> F[Power Spectrum]
    F --> G[Mel Filter Bank]
    G --> H[Log Mel Energies]
    H --> I[Discrete Cosine Transform]
    I --> J[Cepstral Liftering]
    J --> K[Cepstral Mean Normalization]
    K --> L[Delta Coefficients]
    L --> M[Delta-Delta Coefficients]
    M --> N[Feature Vector]
```

### Processing Stages

- **Pre-emphasis** enhances high-frequency components of the speech signal.
- **Framing** divides the audio signal into short overlapping frames.
- **Windowing** reduces spectral leakage before frequency analysis.
- **FFT** converts each frame from the time domain to the frequency domain.
- **Power Spectrum** computes the signal energy at each frequency bin.
- **Mel Filter Bank** maps the spectrum onto the perceptual Mel scale.
- **Log Mel Energies** compress the dynamic range of the filter bank energies.
- **DCT** transforms the log Mel energies into compact MFCC coefficients.
- **Cepstral Liftering** emphasizes useful cepstral information.
- **CMN** reduces channel and recording variations by normalizing the coefficients.
- **Delta** and **Delta-Delta** coefficients capture the temporal dynamics of speech.

---

## Project Structure

```text
mfcc-cpp/
│
├── audio/
│   └── sample.wav
│
├── include/
│   └── mfcc/
│       ├── audio_frame.hpp
│       ├── cmn.hpp
│       ├── config.hpp
│       ├── dct.hpp
│       ├── delta.hpp
│       ├── delta_delta.hpp
│       ├── feature_vector.hpp
│       ├── fft.hpp
│       ├── lifter.hpp
│       ├── log_energy.hpp
│       ├── mel_filterbank.hpp
│       ├── mfcc.hpp
│       ├── pre_emphasis.hpp
│       ├── spectrum.hpp
│       ├── wav.hpp
│       └── window.hpp
│
├── src/
│   ├── audio_frame.cpp
│   ├── cmn.cpp
│   ├── dct.cpp
│   ├── delta.cpp
│   ├── delta_delta.cpp
│   ├── feature_vector.cpp
│   ├── fft.cpp
│   ├── lifter.cpp
│   ├── log_energy.cpp
│   ├── mel_filterbank.cpp
│   ├── mfcc.cpp
│   ├── pre_emphasis.cpp
│   ├── spectrum.cpp
│   ├── wav.cpp
│   └── window.cpp
│
├── examples/
│   └── extract_mfcc.cpp
│
├── tests/
├── docs/
│
├── CMakeLists.txt
├── LICENSE
├── README.md
└── .gitignore
```

The project follows a modular architecture where each stage of the MFCC extraction pipeline is implemented as an independent component. This design improves readability, maintainability, testing, and future extensibility.

---

## Requirements

Before building MFCC-CPP, ensure the following software is installed:

- C++17 compatible compiler
- GCC 8 or later
- Clang 7 or later
- Microsoft Visual Studio 2019 or later
- CMake 3.15 or later
- Git (optional, for cloning the repository)

MFCC-CPP depends only on the C++ Standard Library and does not require any third-party libraries.

---

## Building the Project

Clone the repository:

```bash
git clone <repository-url>
cd mfcc-cpp
```

Generate the build files:

```bash
cmake -S . -B build
```

Build the project:

```bash
cmake --build build
```

After a successful build, the example executable will be generated.

For Visual Studio users, it is typically located at:

```text
build/Debug/extract_mfcc.exe
```

---

## Running the Example

Place a valid **16-bit PCM mono WAV** file at:

```text
audio/sample.wav
```

Run the example program.

**Windows (Visual Studio)**

```bash
.\build\Debug\extract_mfcc.exe
```

**Linux/macOS**

```bash
./build/extract_mfcc
```

The program will prompt you to configure:

- Frame length (ms)
- Frame shift (ms)
- Number of Mel filters
- Number of MFCC coefficients
- Lifter coefficient
- Enable/disable CMN
- Enable/disable Delta coefficients
- Enable/disable Delta-Delta coefficients

After processing, the program displays:

- Number of frames
- MFCC coefficients per frame
- MFCC values of the first frame

The extracted features are also exported to:

```text
mfcc.csv
```
---

## Sample Output

The following output was generated by running the example program with the default sample audio file.

```text
Frame Length (ms): 25
Frame Shift (ms): 10
Number of Mel Filters: 26
Number of MFCC Coefficients: 13
Lifter Value: 0
Use CMN (y/n): y
Use Delta (y/n): y
Use Delta-Delta (y/n): y

Frames: 62
MFCCs/frame: 13

First Frame

C[0]  = -20.1256
C[1]  = -50.8042
C[2]  = 28.5549
C[3]  = 13.5102
C[4]  = -1.07415
C[5]  = 24.3892
C[6]  = -17.9535
C[7]  = -1.82147
C[8]  = -6.37468
C[9]  = -3.35549
C[10] = 20.0928
C[11] = 13.3858
C[12] = 11.2964

MFCC features saved to mfcc.csv
```

The generated `mfcc.csv` file contains one row for each audio frame and one column for each MFCC coefficient. The file can be imported into spreadsheet software or used directly in speech-processing and machine learning applications.

---

## Configuration

MFCC-CPP uses the `MFCCConfig` structure to configure the feature extraction pipeline. The example application prompts for these values at runtime, but they can also be set programmatically.

| Parameter | Description | Default |
|-----------|-------------|---------|
| `sampleRate` | Audio sample rate in Hertz (Hz). Usually obtained from the WAV file. | From input WAV |
| `frameLengthMs` | Length of each analysis frame in milliseconds. | 25 ms |
| `frameShiftMs` | Time between the start of consecutive frames. | 10 ms |
| `numFilters` | Number of triangular Mel filters. | 26 |
| `numMFCC` | Number of MFCC coefficients to compute. | 13 |
| `lifter` | Cepstral liftering coefficient. A value of `0` disables liftering. | 22 |
| `useCMN` | Enables Cepstral Mean Normalization (CMN). | `true` |
| `useDelta` | Computes Delta (first-order derivative) coefficients. | `true` |
| `useDeltaDelta` | Computes Delta-Delta (second-order derivative) coefficients. | `true` |

The default configuration follows commonly used values in speech-processing applications but can be adjusted to suit different datasets and use cases.

---

## Library Usage

The following example demonstrates the basic usage of the MFCC-CPP library.

```cpp
#include <iostream>
#include <vector>

#include "mfcc/config.hpp"
#include "mfcc/feature_vector.hpp"
#include "mfcc/mfcc.hpp"
#include "mfcc/wav.hpp"

int main()
{
    int sampleRate = 0;

    std::vector<float> samples =
        mfcc::Wav::read("audio/sample.wav", sampleRate);

    mfcc::MFCCConfig config;
    config.sampleRate = sampleRate;

    mfcc::MFCC extractor(config);

    mfcc::FeatureVector features =
        extractor.extract(samples);

    std::cout << "Frames: "
              << features.mfcc.size()
              << std::endl;

    std::cout << "MFCCs per frame: "
              << features.mfcc[0].size()
              << std::endl;

    features.saveCSV("mfcc.csv");

    return 0;
}
```

The extracted MFCC coefficients are available through the `FeatureVector` object.

- `features.mfcc` contains the MFCC coefficients.
- `features.delta` contains the Delta coefficients.
- `features.deltaDelta` contains the Delta-Delta coefficients.

The `saveCSV()` function exports the MFCC coefficients to a CSV file for further analysis.

---

## Future Improvements

Future enhancements planned for MFCC-CPP include:

- Support for additional window functions.
- Support for stereo and multi-channel WAV files.
- Support for additional WAV formats (24-bit, 32-bit, and floating-point PCM).
- Voice Activity Detection (VAD).
- Real-time and streaming MFCC extraction.
- Additional speech features such as Filter Bank Energies (FBE) and Log Mel Spectrograms.
- Performance optimizations for FFT and Mel filter bank computation.
- Expanded unit testing and benchmark suite.
- Automatic API documentation generation using Doxygen.

---

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.