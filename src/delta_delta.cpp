#include "mfcc/delta_delta.hpp"

namespace mfcc
{

//----------------------------------------------------------
// Delta-Delta (Acceleration) Computation
//----------------------------------------------------------
//
// Delta-Delta coefficients represent the second-order time
// derivatives of the MFCC features.
//
// They describe how the Delta coefficients change over time,
// capturing the acceleration of the speech signal.
//
// The computation uses the standard regression formula:
//
//                  N
//                Σ n(d[t+n] - d[t-n])
// Δ²(t) = -------------------------------
//               2 Σ n²
//
// where:
//
//     d      = Delta coefficients
//     N      = Regression window size
//     Δ²(t)  = Delta-Delta coefficient at frame t
//
// Boundary frames are handled by replicating the nearest
// available frame.
//----------------------------------------------------------

std::vector<std::vector<float>>
DeltaDelta::compute(
    const std::vector<std::vector<float>>& delta,
    int window)
{
    // Return an empty result if there are no Delta features.
    if (delta.empty())
        return {};

    const int numFrames =
        static_cast<int>(delta.size());

    const int numCoeffs =
        static_cast<int>(delta[0].size());

    // Allocate the output matrix.
    std::vector<std::vector<float>> deltaDelta(
        numFrames,
        std::vector<float>(numCoeffs, 0.0f));

    // Compute the normalization denominator:
    //
    //      2 * Σ n²
    //
    float denominator = 0.0f;

    for (int i = 1; i <= window; ++i)
    {
        denominator += i * i;
    }

    denominator *= 2.0f;

    // Compute Delta-Delta coefficients for every frame.
    for (int t = 0; t < numFrames; ++t)
    {
        for (int c = 0; c < numCoeffs; ++c)
        {
            float numerator = 0.0f;

            // Apply the regression formula.
            for (int n = 1; n <= window; ++n)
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
                    (delta[next][c] - delta[prev][c]);
            }

            deltaDelta[t][c] =
                numerator / denominator;
        }
    }

    return deltaDelta;
}

} // namespace mfcc