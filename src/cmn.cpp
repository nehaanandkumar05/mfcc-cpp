#include "mfcc/cmn.hpp"

namespace mfcc
{

//----------------------------------------------------------
// Cepstral Mean Normalization (CMN)
//----------------------------------------------------------
//
// Cepstral Mean Normalization removes constant channel and
// recording effects by subtracting the mean of each MFCC
// coefficient across all frames.
//
// For each coefficient:
//
//     c'(i) = c(i) - mean(c)
//
// where:
//     c(i)     = original MFCC coefficient
//     mean(c)  = average value of that coefficient across
//                all frames
//     c'(i)    = normalized coefficient
//
// CMN improves robustness against microphone characteristics
// and slowly varying background conditions.
//----------------------------------------------------------

std::vector<std::vector<float>>
CMN::apply(const std::vector<std::vector<float>>& features)
{
    // Return an empty result if there are no feature vectors.
    if (features.empty())
        return {};

    const std::size_t numFrames = features.size();
    const std::size_t numCoeffs = features[0].size();

    // Copy the original feature vectors so they can be
    // normalized without modifying the input.
    std::vector<std::vector<float>> normalized = features;

    // Compute the mean value for each MFCC coefficient.
    std::vector<float> mean(numCoeffs, 0.0f);

    for (std::size_t frame = 0; frame < numFrames; ++frame)
    {
        for (std::size_t coeff = 0; coeff < numCoeffs; ++coeff)
        {
            mean[coeff] += features[frame][coeff];
        }
    }

    // Convert accumulated sums into averages.
    for (std::size_t coeff = 0; coeff < numCoeffs; ++coeff)
    {
        mean[coeff] /= static_cast<float>(numFrames);
    }

    // Subtract the mean from every coefficient in every frame.
    for (std::size_t frame = 0; frame < numFrames; ++frame)
    {
        for (std::size_t coeff = 0; coeff < numCoeffs; ++coeff)
        {
            normalized[frame][coeff] -= mean[coeff];
        }
    }

    return normalized;
}

} // namespace mfcc