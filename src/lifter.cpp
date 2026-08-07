#include "mfcc/lifter.hpp"

#include <cmath>

namespace mfcc
{

//----------------------------------------------------------
// Cepstral Liftering
//----------------------------------------------------------
//
// Cepstral liftering scales the MFCC coefficients to improve
// their representation.
//
// Lower-order coefficients primarily represent the vocal
// tract envelope, while higher-order coefficients capture
// finer spectral details. Applying a lifter can emphasize
// or de-emphasize certain coefficients depending on the
// chosen lifter coefficient.
//
// The scaling factor is computed as:
//
//      L(n) = 1 + (L / 2) * sin(πn / L)
//
// where:
//
//      n = MFCC coefficient index
//      L = Lifter coefficient
//
// If the lifter coefficient is zero, the MFCCs are returned
// unchanged.
//----------------------------------------------------------

std::vector<float> Lifter::apply(
    const std::vector<float>& mfcc,
    int lifterCoefficient)
{
    // If liftering is disabled, return the original MFCCs.
    if (lifterCoefficient <= 0)
    {
        return mfcc;
    }

    constexpr float PI =
        3.14159265358979323846f;

    // Copy the input coefficients.
    std::vector<float> lifted = mfcc;

    // Apply the cepstral liftering factor to each coefficient.
    for (size_t i = 0; i < mfcc.size(); ++i)
    {
        float factor =
            1.0f +
            (lifterCoefficient / 2.0f) *
            std::sin(
                PI *
                static_cast<float>(i) /
                lifterCoefficient);

        lifted[i] *= factor;
    }

    return lifted;
}

} // namespace mfcc