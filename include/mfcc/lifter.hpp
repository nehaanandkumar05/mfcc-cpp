#ifndef MFCC_LIFTER_HPP
#define MFCC_LIFTER_HPP

#include <vector>

namespace mfcc
{

/**
 * @brief Cepstral liftering utility.
 *
 * Applies cepstral liftering to MFCC coefficients.
 * Liftering scales the cepstral coefficients to
 * emphasize higher-order coefficients and improve
 * feature representation for speech recognition.
 *
 * If the lifter value is zero or negative, the
 * coefficients are returned unchanged.
 */
class Lifter
{
public:

    /**
     * @brief Applies cepstral liftering.
     *
     * Each coefficient is multiplied by a liftering
     * weight computed from the specified lifter value.
     *
     * @param mfcc MFCC coefficients.
     * @param lifter Lifter parameter (default: 22).
     * @return Liftered MFCC coefficients.
     */
    static std::vector<float> apply(
        const std::vector<float>& mfcc,
        int lifter = 22);
};

} // namespace mfcc

#endif // MFCC_LIFTER_HPP