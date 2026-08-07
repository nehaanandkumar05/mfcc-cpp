#include "mfcc/delta.hpp"

namespace mfcc
{

//----------------------------------------------------------
// Delta (First-Order Derivative) Computation
//----------------------------------------------------------
//
// Delta coefficients represent the rate of change of the MFCC
// features over time. They capture the dynamic characteristics
// of speech that static MFCCs alone cannot represent.
//
// The computation uses the standard regression formula:
//
//                 N
//               Σ n(c[t+n] - c[t-n])
// Δ(t) = -------------------------------
//              2 Σ n²
//
// where:
//
//     c      = Static MFCC coefficient
//     N      = Regression window size
//     Δ(t)   = Delta coefficient at frame t
//
// Boundary frames are handled by replicating the nearest
// available frame.
//----------------------------------------------------------

std::vector<std::vector<float>>
Delta::compute(
    const std::vector<std::vector<float>>& features,
    int window)
{
    // Return an empty result if there are no feature vectors.
    if (features.empty())
        return {};

    const int numFrames =
        static_cast<int>(features.size());

    const int numCoeffs =
        static_cast<int>(features[0].size());

    // Allocate the output matrix.
    std::vector<std::vector<float>> delta(
        numFrames,
        std::vector<float>(numCoeffs, 0.0f));

    // Compute the normalization denominator:
    //
    //      2 * Σ n²
    //
    float denominator = 0.0f;

    for (int n = 1; n <= window; n++)
    {
        denominator += n * n;
    }

    denominator *= 2.0f;

    // Compute Delta coefficients for every frame.
    for (int t = 0; t < numFrames; t++)
    {
        for (int c = 0; c < numCoeffs; c++)
        {
            float numerator = 0.0f;

            // Apply the regression formula.
            for (int n = 1; n <= window; n++)
            {
                int prev = t - n;
                int next = t + n;

                // Replicate boundary frames instead of
                // accessing invalid indices.
                if (prev < 0)
                    prev = 0;

                if (next >= numFrames)
                    next = numFrames - 1;

                numerator +=
                    n *
                    (features[next][c]
                    - features[prev][c]);
            }

            delta[t][c] =
                numerator / denominator;
        }
    }

    return delta;
}

} // namespace mfcc