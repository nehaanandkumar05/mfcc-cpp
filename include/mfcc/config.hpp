#ifndef MFCC_CONFIG_HPP
#define MFCC_CONFIG_HPP

namespace mfcc
{

/**
 * @brief Configuration parameters for MFCC extraction.
 *
 * This structure stores all user-configurable parameters used
 * throughout the MFCC extraction pipeline.
 */
struct MFCCConfig
{
    /**
     * @brief Audio sample rate in Hertz.
     */
    int sampleRate = 16000;

    /**
     * @brief Frame length in milliseconds.
     */
    float frameLengthMs = 25.0f;

    /**
     * @brief Frame shift in milliseconds.
     */
    float frameShiftMs = 10.0f;

    /**
     * @brief Number of Mel filter bank channels.
     */
    int numFilters = 26;

    /**
     * @brief Number of MFCC coefficients to retain.
     */
    int numMFCC = 13;

    /**
     * @brief Cepstral liftering parameter.
     *
     * Set to 0 to disable liftering.
     */
    int lifter = 22;

    /**
     * @brief Enables Cepstral Mean Normalization (CMN).
     */
    bool useCMN = true;

    /**
     * @brief Enables first-order delta coefficients.
     */
    bool useDelta = true;

    /**
     * @brief Enables second-order delta-delta coefficients.
     */
    bool useDeltaDelta = true;
};

} // namespace mfcc

#endif