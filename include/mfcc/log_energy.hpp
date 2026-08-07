#ifndef MFCC_LOG_ENERGY_HPP
#define MFCC_LOG_ENERGY_HPP

#include <vector>

namespace mfcc
{

/**
 * @brief Log-energy computation utility.
 *
 * Converts Mel filter bank energies into their logarithmic form.
 * Taking the logarithm approximates the logarithmic perception
 * of loudness by the human auditory system and prepares the
 * features for the Discrete Cosine Transform (DCT).
 */
class LogEnergy
{
public:

    /**
     * @brief Computes the natural logarithm of Mel energies.
     *
     * Very small energy values are clamped to a minimum value
     * before taking the logarithm to avoid numerical issues
     * such as log(0).
     *
     * @param melEnergies Mel filter bank energies.
     * @param epsilon Minimum allowed energy value.
     * @return Log Mel energies.
     */
    static std::vector<float> compute(
        const std::vector<float>& melEnergies,
        float epsilon = 1e-10f);
};

} // namespace mfcc

#endif // MFCC_LOG_ENERGY_HPP