#ifndef MFCC_DCT_HPP
#define MFCC_DCT_HPP

#include <vector>

namespace mfcc
{

/**
 * @brief Discrete Cosine Transform (DCT) utility.
 *
 * Converts log Mel filter bank energies into Mel-Frequency
 * Cepstral Coefficients (MFCCs) using the Type-II DCT.
 *
 * The DCT decorrelates the Mel energies and concentrates
 * most of the signal information into the lower coefficients.
 */
class DCT
{
public:

    /**
     * @brief Computes MFCC coefficients using the Type-II DCT.
     *
     * @param logMelEnergies Log Mel filter bank energies.
     * @param numMFCC Number of MFCC coefficients to compute.
     * @param normalize If true, applies orthogonal normalization.
     * @return MFCC coefficient vector.
     */
    static std::vector<float> compute(
        const std::vector<float>& logMelEnergies,
        int numMFCC,
        bool normalize = true);
};

} // namespace mfcc

#endif