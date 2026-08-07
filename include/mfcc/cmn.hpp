#ifndef MFCC_CMN_HPP
#define MFCC_CMN_HPP

#include <vector>

namespace mfcc
{

/**
 * @brief Cepstral Mean Normalization (CMN) utility.
 *
 * Performs Cepstral Mean Normalization by subtracting the
 * mean value of each MFCC coefficient across all frames.
 *
 * CMN reduces the effects of channel distortion,
 * microphone characteristics, and slowly varying
 * background noise, improving the robustness of
 * speech features.
 */
class CMN
{
public:

    /**
     * @brief Applies Cepstral Mean Normalization.
     *
     * Computes the mean of each MFCC coefficient over all
     * frames and subtracts it from every frame.
     *
     * @param mfcc Matrix of MFCC features
     *             (frames × coefficients).
     * @return Normalized MFCC feature matrix.
     */
    static std::vector<std::vector<float>> apply(
        const std::vector<std::vector<float>>& mfcc);
};

} // namespace mfcc

#endif // MFCC_CMN_HPP