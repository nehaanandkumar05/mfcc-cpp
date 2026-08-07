#ifndef MFCC_MEL_FILTERBANK_HPP
#define MFCC_MEL_FILTERBANK_HPP

#include <vector>

namespace mfcc
{

/**
 * @brief Creates and applies a bank of triangular Mel filters.
 *
 * The Mel filter bank converts the linear FFT power spectrum into
 * perceptually spaced Mel-frequency bands, approximating the
 * frequency resolution of human hearing.
 */

class MelFilterBank
{
public:

/**
 * @brief Constructs a Mel filter bank.
 *
 * @param sampleRate Audio sample rate.
 * @param fftSize FFT size.
 * @param numFilters Number of triangular Mel filters.
 */

MelFilterBank(
    int sampleRate,
    int fftSize,
    int numFilters);

/**
 * @brief Applies the Mel filter bank to a power spectrum.
 *
 * Computes the energy contained in each triangular Mel filter.
 *
 * @param powerSpectrum Power spectrum obtained from the FFT.
 * @return One energy value for each Mel filter.
 */

std::vector<float> compute(
    const std::vector<float>& powerSpectrum);

private:

    int sampleRate_;
    int fftSize_;
    int numFilters_;

    std::vector<int> fftBins_;
    std::vector<std::vector<float>> filters_;

/**
 * @brief Converts frequency from Hertz to Mel scale.
 */
static float hzToMel(float hz);

/**
 * @brief Converts frequency from Mel scale to Hertz.
 */
static float melToHz(float mel);

/**
 * @brief Generates all triangular Mel filters and their FFT bin mappings.
 */
void createFilterBank();
};

}

#endif