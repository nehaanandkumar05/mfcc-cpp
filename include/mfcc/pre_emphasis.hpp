#ifndef MFCC_PRE_EMPHASIS_HPP
#define MFCC_PRE_EMPHASIS_HPP

#include <vector>

namespace mfcc
{

/**
 * @brief Pre-emphasis filter utility.
 *
 * Applies a first-order high-pass filter to an audio signal
 * before framing. Pre-emphasis amplifies higher-frequency
 * components, improving the representation of speech sounds
 * and compensating for the natural spectral tilt of speech.
 *
 * The filter is defined as:
 *
 *     y[n] = x[n] - α · x[n-1]
 *
 * where α is typically 0.97.
 */
class PreEmphasis
{
public:

    /**
     * @brief Applies pre-emphasis to an audio signal.
     *
     * @param samples Input audio samples.
     * @param coefficient Pre-emphasis coefficient (default: 0.97).
     * @return Pre-emphasized audio signal.
     */
    static std::vector<float> apply(
        const std::vector<float>& samples,
        float coefficient = 0.97f);
};

} // namespace mfcc

#endif // MFCC_PRE_EMPHASIS_HPP