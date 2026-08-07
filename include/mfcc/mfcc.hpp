#pragma once

#include "mfcc/config.hpp"
#include "mfcc/feature_vector.hpp"
#include "mfcc/mel_filterbank.hpp"
#include <vector>

namespace mfcc
{

/**
 * @brief Computes Mel-Frequency Cepstral Coefficients (MFCCs).
 *
 * This class performs the complete MFCC extraction pipeline:
 * 1. Pre-emphasis
 * 2. Framing
 * 3. Windowing
 * 4. FFT
 * 5. Power Spectrum
 * 6. Mel Filter Bank
 * 7. Log Mel Energies
 * 8. Discrete Cosine Transform (DCT)
 * 9. Cepstral Liftering
 * 10. Cepstral Mean Normalization (CMN)
 * 11. Delta and Delta-Delta computation
 */

class MFCC{

public:

/**
 * @brief Creates an MFCC extractor using the supplied configuration.
 *
 * @param config Configuration parameters for MFCC extraction.
 */

explicit MFCC(const MFCCConfig& config);

/**
 * @brief Creates an MFCC extractor using basic parameters.
 *
 * @param sampleRate Audio sample rate in Hz.
 * @param frameLengthMs Frame length in milliseconds.
 * @param frameShiftMs Frame shift in milliseconds.
 * @param numMFCC Number of MFCC coefficients to compute.
 */

    MFCC(
        int sampleRate,
        float frameLengthMs = 25.0f,
        float frameShiftMs = 10.0f,
        int numMFCC = 13);

    
    void setDebug(bool debug)
    {
        debug_ = debug;
    }

/**
 * @brief Extracts MFCC features from an audio signal.
 *
 * @param samples Input mono audio samples.
 * @return A FeatureVector containing MFCC, Delta, and Delta-Delta features.
 */

    FeatureVector extract(
        const std::vector<float>& samples);

private:

    int sampleRate_;
    float frameLengthMs_;
    float frameShiftMs_;

    int numFilters_;
    int numMFCC_;

    int fftSize_;

    bool debug_ = false;

    MelFilterBank melFilterBank_;
};

} 