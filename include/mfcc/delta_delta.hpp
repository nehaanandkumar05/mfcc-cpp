#ifndef MFCC_DELTA_DELTA_HPP
#define MFCC_DELTA_DELTA_HPP

#include <vector>

namespace mfcc
{

/**
 * @brief Delta-Delta (second-order derivative) computation utility.
 *
 * Computes the second temporal derivative of MFCC features by
 * applying the delta computation to the delta coefficients.
 *
 * Delta-Delta coefficients capture the acceleration of the
 * speech features, providing additional dynamic information
 * useful for speech recognition and speaker identification.
 */
class DeltaDelta
{
public:

    /**
     * @brief Computes Delta-Delta coefficients.
     *
     * The second-order derivatives are calculated from the
     * delta coefficients using neighboring frames.
     * Boundary frames are handled by replicating the nearest
     * available frame.
     *
     * @param delta Matrix of delta coefficients
     *              (frames × coefficients).
     * @param window Number of neighboring frames on each side
     *               used for derivative estimation.
     *               Default is 2.
     * @return Matrix of Delta-Delta coefficients.
     */
    static std::vector<std::vector<float>> compute(
        const std::vector<std::vector<float>>& delta,
        int window = 2);
};

} // namespace mfcc

#endif // MFCC_DELTA_DELTA_HPP