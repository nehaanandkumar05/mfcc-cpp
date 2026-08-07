#ifndef MFCC_DELTA_HPP
#define MFCC_DELTA_HPP

#include <vector>

namespace mfcc
{

/**
 * @brief Delta (first-order derivative) computation utility.
 *
 * Computes the first temporal derivative of MFCC features.
 * Delta coefficients capture the rate of change of the
 * cepstral coefficients over time, providing dynamic
 * information about the speech signal.
 */
class Delta
{
public:

    /**
     * @brief Computes delta coefficients.
     *
     * The delta features are calculated using neighboring
     * frames. Boundary frames are handled by replicating
     * the nearest available frame.
     *
     * @param mfcc Matrix of MFCC features
     *             (frames × coefficients).
     * @param window Number of neighboring frames on each side
     *               used for derivative estimation.
     *               Default is 2.
     * @return Matrix of delta coefficients.
     */
    static std::vector<std::vector<float>> compute(
        const std::vector<std::vector<float>>& mfcc,
        int window = 2);
};

} // namespace mfcc

#endif // MFCC_DELTA_HPP