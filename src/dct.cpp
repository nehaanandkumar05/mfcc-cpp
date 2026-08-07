#include "mfcc/dct.hpp"

#include <cmath>
#include <stdexcept>

namespace mfcc
{

//----------------------------------------------------------
// Discrete Cosine Transform (DCT-II)
//----------------------------------------------------------
//
// The Discrete Cosine Transform converts the log Mel filter
// bank energies into Mel-Frequency Cepstral Coefficients
// (MFCCs).
//
// The DCT decorrelates the filter bank energies so that most
// of the important speech information is concentrated in the
// first few coefficients.
//
// The Type-II DCT is defined as:
//
//             M-1
// C(k) = Σ S(n) cos[ π(n + 0.5)k / M ]
//             n=0
//
// where:
//
//     S(n) = Log Mel filter bank energy
//     M    = Number of Mel filters
//     C(k) = k-th MFCC coefficient
//
// Optional orthogonal normalization is applied to produce
// coefficients compatible with standard MFCC implementations.
//----------------------------------------------------------

std::vector<float> DCT::compute(
    const std::vector<float>& logMelEnergies,
    int numMFCC,
    bool normalize)
{
    // Ensure the input contains at least one Mel energy.
    if (logMelEnergies.empty())
    {
        throw std::invalid_argument(
            "DCT: input vector is empty.");
    }

    // The requested number of coefficients must be positive.
    if (numMFCC <= 0)
    {
        throw std::invalid_argument(
            "numMFCC must be greater than zero.");
    }

    const int numFilters =
        static_cast<int>(logMelEnergies.size());

    // It is not possible to compute more MFCCs than the
    // available Mel filter bank energies.
    if (numMFCC > numFilters)
    {
        throw std::invalid_argument(
            "numMFCC cannot exceed the number of Mel filters.");
    }

    constexpr float PI =
        3.14159265358979323846f;

    std::vector<float> coefficients(
        numMFCC,
        0.0f);

    // Compute each MFCC coefficient.
    for (int k = 0; k < numMFCC; k++)
    {
        float sum = 0.0f;

        // Accumulate contributions from every Mel filter.
        for (int n = 0; n < numFilters; n++)
        {
            sum +=
                logMelEnergies[n] *
                std::cos(
                    PI *
                    (n + 0.5f) *
                    k /
                    numFilters);
        }

        // Apply orthogonal normalization if requested.
        if (normalize)
        {
            if (k == 0)
            {
                // First coefficient uses a different scaling.
                sum *= std::sqrt(
                    1.0f / numFilters);
            }
            else
            {
                sum *= std::sqrt(
                    2.0f / numFilters);
            }
        }

        coefficients[k] = sum;
    }

    return coefficients;
}

} // namespace mfcc