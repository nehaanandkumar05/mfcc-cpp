#include "mfcc/mel_filterbank.hpp"

#include <algorithm>
#include <cmath>

namespace mfcc
{

//----------------------------------------------------------
// Mel Filter Bank
//----------------------------------------------------------
//
// This file implements the Mel filter bank used in MFCC
// extraction.
//
// The Mel filter bank converts the linear FFT power spectrum
// into a perceptually meaningful frequency representation.
//
// The process consists of:
//
// 1. Converting the frequency range from Hertz to Mel.
// 2. Equally spacing filter center frequencies on the Mel scale.
// 3. Converting those frequencies back to Hertz.
// 4. Mapping them to FFT bin indices.
// 5. Constructing overlapping triangular filters.
// 6. Computing one energy value for each filter.
//
// The resulting Mel energies are later transformed using the
// logarithm and the Discrete Cosine Transform (DCT) to produce
// the final MFCC coefficients.
//----------------------------------------------------------

//----------------------------------------------------------
// Constructor
//----------------------------------------------------------
MelFilterBank::MelFilterBank(
    int sampleRate,
    int fftSize,
    int numFilters)
    :
    sampleRate_(sampleRate),
    fftSize_(fftSize),
    numFilters_(numFilters)
{
    createFilterBank();
}

//----------------------------------------------------------
// Converts a frequency from Hertz to the Mel scale.
//
// Formula:
//
//      Mel = 2595 × log10(1 + Hz / 700)
//----------------------------------------------------------
float MelFilterBank::hzToMel(float hz)
{
    return 2595.0f *
           std::log10(1.0f + hz / 700.0f);
}

//----------------------------------------------------------
// Converts a frequency from the Mel scale back to Hertz.
//
// Formula:
//
//      Hz = 700 × (10^(Mel / 2595) − 1)
//----------------------------------------------------------
float MelFilterBank::melToHz(float mel)
{
    return 700.0f *
           (std::pow(10.0f, mel / 2595.0f) - 1.0f);
}

//----------------------------------------------------------
// Builds the triangular Mel filter bank.
//
// Each filter overlaps with its neighboring filters,
// producing a smooth representation of spectral energy.
//----------------------------------------------------------
void MelFilterBank::createFilterBank()
{
    filters_.clear();
    fftBins_.clear();

    //------------------------------------------------------
    // Compute the lowest and highest Mel frequencies.
    //------------------------------------------------------
    const float lowMel = hzToMel(0.0f);
    const float highMel = hzToMel(sampleRate_ / 2.0f);

    //------------------------------------------------------
    // Generate equally spaced points on the Mel scale.
    //------------------------------------------------------
    std::vector<float> melPoints(numFilters_ + 2);

    for (int i = 0; i < numFilters_ + 2; i++)
    {
        melPoints[i] =
            lowMel +
            (highMel - lowMel) *
            static_cast<float>(i) /
            (numFilters_ + 1);
    }

    //------------------------------------------------------
    // Convert Mel frequencies into FFT bin indices.
    //------------------------------------------------------
    fftBins_.resize(numFilters_ + 2);

    int spectrumSize = fftSize_ / 2 + 1;

    for (int i = 0; i < numFilters_ + 2; i++)
    {
        float hz = melToHz(melPoints[i]);

        fftBins_[i] =
            static_cast<int>(
                std::floor(
                    (fftSize_ + 1) *
                    hz /
                    sampleRate_));

        // Ensure the index remains inside the FFT spectrum.
        fftBins_[i] =
            std::clamp(
                fftBins_[i],
                0,
                spectrumSize - 1);
    }

    //------------------------------------------------------
    // Allocate storage for the filter bank.
    //------------------------------------------------------
    filters_.assign(
        numFilters_,
        std::vector<float>(
            spectrumSize,
            0.0f));

    //------------------------------------------------------
    // Construct each triangular filter.
    //------------------------------------------------------
    for (int m = 1; m <= numFilters_; m++)
    {
        int left   = fftBins_[m - 1];
        int center = fftBins_[m];
        int right  = fftBins_[m + 1];

        // Ensure valid triangle boundaries.
        if (center <= left)
            center = left + 1;

        if (right <= center)
            right = center + 1;

        center = std::min(center, spectrumSize - 1);
        right  = std::min(right, spectrumSize - 1);

        //--------------------------------------------------
        // Rising edge of the triangle.
        //--------------------------------------------------
        for (int k = left; k < center; k++)
        {
            filters_[m - 1][k] =
                static_cast<float>(k - left) /
                (center - left);
        }

        //--------------------------------------------------
        // Falling edge of the triangle.
        //--------------------------------------------------
        for (int k = center; k <= right; k++)
        {
            filters_[m - 1][k] =
                static_cast<float>(right - k) /
                (right - center);
        }
    }
}

//----------------------------------------------------------
// Applies the Mel filter bank to a power spectrum.
//
// Each filter computes a weighted sum of the FFT power
// spectrum, producing one Mel energy value.
//----------------------------------------------------------
std::vector<float> MelFilterBank::compute(
    const std::vector<float>& powerSpectrum)
{
    // Initialize energies with a small positive value.
    std::vector<float> melEnergies(
        numFilters_,
        1e-10f);

    int bins =
        std::min(
            static_cast<int>(powerSpectrum.size()),
            static_cast<int>(filters_[0].size()));

    //------------------------------------------------------
    // Compute the energy of each Mel filter.
    //------------------------------------------------------
    for (int m = 0; m < numFilters_; m++)
    {
        float energy = 0.0f;

        for (int k = 0; k < bins; k++)
        {
            energy +=
                powerSpectrum[k] *
                filters_[m][k];
        }

        // Prevent invalid or zero energy values.
        if (std::isnan(energy) || energy < 1e-10f)
        {
            energy = 1e-10f;
        }

        melEnergies[m] = energy;
    }

    return melEnergies;
}

} // namespace mfcc