#include "mfcc/spectrum.hpp"

namespace mfcc
{

//----------------------------------------------------------
// Power Spectrum Computation
//----------------------------------------------------------
//
// This file computes the power spectrum from the FFT output.
//
// The FFT produces complex frequency-domain values. The power
// spectrum represents the energy at each frequency bin and is
// computed as:
//
//      Power = Real² + Imaginary²
//
// Since the FFT of a real-valued signal is symmetric, only the
// first half of the spectrum (including the DC and Nyquist
// components) is required for subsequent MFCC processing.
//----------------------------------------------------------

std::vector<float> Spectrum::compute(
    const std::vector<std::complex<float>>& fftOutput)
{
    // Total number of FFT points.
    int N = static_cast<int>(fftOutput.size());

    // Only keep the non-redundant half of the spectrum.
    int spectrumSize = N / 2 + 1;

    // Allocate the power spectrum.
    std::vector<float> power(spectrumSize);

    //------------------------------------------------------
    // Compute the power at each frequency bin.
    //
    // Power = Real² + Imaginary²
    //------------------------------------------------------
    for (int i = 0; i < spectrumSize; i++)
    {
        float real = fftOutput[i].real();
        float imag = fftOutput[i].imag();

        power[i] =
            real * real +
            imag * imag;
    }

    return power;
}

} // namespace mfcc