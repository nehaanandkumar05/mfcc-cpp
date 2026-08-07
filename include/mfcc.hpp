#ifndef MFCC_MFCC_HPP
#define MFCC_MFCC_HPP

#include <vector>

#include "config.hpp"
#include "feature_vector.hpp"
#include "mel_filterbank.hpp"

namespace mfcc
{

class MFCC
{
public:

    // Main constructor
    explicit MFCC(const MFCCConfig& config);

    // Backward-compatible constructor
    MFCC(
        int sampleRate,
        float frameLengthMs = 25.0f,
        float frameShiftMs = 10.0f,
        int numMFCC = 13);

    // Extract MFCC features
    FeatureVector extract(
        const std::vector<float>& samples);

    // Enable/disable debug printing
    void setDebug(bool value)
    {
        debug_ = value;
    }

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

#endif