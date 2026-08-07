#ifndef MFCC_FEATURE_VECTOR_HPP
#define MFCC_FEATURE_VECTOR_HPP

#include <string>
#include <vector>

namespace mfcc
{

/**
 * @brief Stores extracted MFCC feature vectors.
 *
 * A FeatureVector contains:
 * - MFCC coefficients
 * - Delta coefficients
 * - Delta-Delta coefficients
 *
 * Each matrix is organized as:
 *
 *     frames × coefficients
 */
class FeatureVector
{
public:

    /**
     * @brief Construct a FeatureVector.
     *
     * @param mfcc MFCC coefficient matrix.
     * @param delta Delta coefficient matrix.
     * @param deltaDelta Delta-Delta coefficient matrix.
     */
    FeatureVector(
        const std::vector<std::vector<float>>& mfcc,
        const std::vector<std::vector<float>>& delta,
        const std::vector<std::vector<float>>& deltaDelta)
        :
        mfcc(mfcc),
        delta(delta),
        deltaDelta(deltaDelta)
    {
    }

    /**
     * @brief Save MFCC coefficients to a CSV file.
     *
     * @param filename Output CSV filename.
     */
    void saveCSV(const std::string& filename) const;

    /// MFCC coefficients
    std::vector<std::vector<float>> mfcc;

    /// Delta coefficients
    std::vector<std::vector<float>> delta;

    /// Delta-Delta coefficients
    std::vector<std::vector<float>> deltaDelta;
};

} // namespace mfcc

#endif // MFCC_FEATURE_VECTOR_HPP