#include <iostream>
#include <iomanip>
#include <vector>

#include "mfcc/fft.hpp"
#include "mfcc/spectrum.hpp"
#include "mfcc/mel_filterbank.hpp"

int main()
{
    // Example signal (8 samples)
    std::vector<float> signal =
    {
        1.0f,
        2.0f,
        3.0f,
        4.0f,
        5.0f,
        6.0f,
        7.0f,
        8.0f
    };

    // FFT
    auto fft = mfcc::FFT::compute(signal);

    // Power Spectrum
    auto powerSpectrum =
        mfcc::Spectrum::compute(fft);

    // Mel Filter Bank
    mfcc::MelFilterBank mel(
        16000,   // Sample rate
        512,       // FFT size
        26       // Number of filters
    );

    auto melEnergies =
        mel.compute(powerSpectrum);

    std::cout << "\n===== Mel Filter Bank Output =====\n\n";

    std::cout << std::fixed
              << std::setprecision(6);

    for (size_t i = 0; i < melEnergies.size(); i++)
    {
        std::cout
            << "Filter "
            << std::setw(2)
            << i + 1
            << " : "
            << melEnergies[i]
            << '\n';
    }

    return 0;
}