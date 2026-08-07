#include "mfcc/mfcc.hpp"

#include "mfcc/audio_frame.hpp"
#include "mfcc/cmn.hpp"
#include "mfcc/dct.hpp"
#include "mfcc/delta.hpp"
#include "mfcc/delta_delta.hpp"
#include "mfcc/fft.hpp"
#include "mfcc/lifter.hpp"
#include "mfcc/log_energy.hpp"
#include "mfcc/pre_emphasis.hpp"
#include "mfcc/spectrum.hpp"
#include "mfcc/window.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace mfcc
{

//----------------------------------------------------------
// MFCC Constructor
//----------------------------------------------------------
//
// Constructs an MFCC extractor using the supplied
// configuration.
//
// The constructor:
//
// 1. Stores the configuration parameters.
// 2. Computes the FFT size.
// 3. Creates the Mel filter bank.
// 4. Validates the configuration.
//----------------------------------------------------------

MFCC::MFCC(const MFCCConfig& config)
    :
    sampleRate_(config.sampleRate),
    frameLengthMs_(config.frameLengthMs),
    frameShiftMs_(config.frameShiftMs),
    numFilters_(std::max(config.numFilters, config.numMFCC)),
    numMFCC_(config.numMFCC),
    fftSize_(
        FFT::nextPowerOfTwo(
            static_cast<int>(
                config.sampleRate *
                config.frameLengthMs /
                1000.0f))),
    melFilterBank_(
        config.sampleRate,
        fftSize_,
        std::max(config.numFilters, config.numMFCC))
{
    // Validate sample rate.
    if (config.sampleRate <= 0)
    {
        throw std::invalid_argument(
            "Sample rate must be positive.");
    }

    // Validate number of MFCC coefficients.
    if (config.numMFCC <= 0)
    {
        throw std::invalid_argument(
            "numMFCC must be greater than zero.");
    }

    // Validate number of Mel filters.
    if (config.numFilters <= 0)
    {
        throw std::invalid_argument(
            "numFilters must be greater than zero.");
    }
}

//----------------------------------------------------------
// Backward-compatible constructor.
//
// Creates a default configuration and forwards it to the
// main constructor.
//----------------------------------------------------------

MFCC::MFCC(
    int sampleRate,
    float frameLengthMs,
    float frameShiftMs,
    int numMFCC)
    :
    MFCC(
        MFCCConfig{
            sampleRate,
            frameLengthMs,
            frameShiftMs,
            std::max(26, numMFCC),
            numMFCC,
            22,
            true,
            true,
            true
        })
{
}

//----------------------------------------------------------
// Extracts MFCC features from an audio signal.
//
// Processing pipeline:
//
// 1. Pre-emphasis
// 2. Framing
// 3. Windowing
// 4. Zero-padding
// 5. FFT
// 6. Power spectrum
// 7. Mel filter bank
// 8. Log Mel energies
// 9. Discrete Cosine Transform (DCT)
// 10. Cepstral liftering
// 11. Cepstral Mean Normalization (CMN)
// 12. Delta computation
// 13. Delta-Delta computation
//----------------------------------------------------------

FeatureVector MFCC::extract(
    const std::vector<float>& samples)
{
    std::vector<std::vector<float>> mfcc;

    //------------------------------------------------------
    // Apply pre-emphasis.
    //------------------------------------------------------
    auto emphasized =
        PreEmphasis::apply(samples);

    //------------------------------------------------------
    // Divide the signal into overlapping frames.
    //------------------------------------------------------
    auto frames =
        AudioFrame::split(
            emphasized,
            sampleRate_,
            frameLengthMs_,
            frameShiftMs_);

    //------------------------------------------------------
    // Process each frame independently.
    //------------------------------------------------------
    for (const auto& frame : frames)
    {
        //--------------------------------------------------
        // Apply the Hamming window.
        //--------------------------------------------------
        std::vector<float> windowed = frame;

        auto window =
            Window::hamming(
                static_cast<int>(windowed.size()));

        Window::apply(
            windowed,
            window);

        //--------------------------------------------------
        // Zero-pad to the FFT size.
        //--------------------------------------------------
        windowed.resize(
            fftSize_,
            0.0f);

        //--------------------------------------------------
        // Compute the FFT.
        //--------------------------------------------------
        auto fft =
            FFT::compute(windowed);

        //--------------------------------------------------
        // Compute the power spectrum.
        //--------------------------------------------------
        auto spectrum =
            Spectrum::compute(fft);

        //--------------------------------------------------
        // Compute Mel filter bank energies.
        //--------------------------------------------------
        auto mel =
            melFilterBank_.compute(spectrum);

        if (debug_)
        {
            std::cout << "\nMel energies:\n";

            for (float value : mel)
            {
                std::cout << value << " ";
            }

            std::cout << "\n";
        }

        //--------------------------------------------------
        // Compute log Mel energies.
        //--------------------------------------------------
        auto logMel =
            LogEnergy::compute(mel);

        if (debug_)
        {
            std::cout << "\nLog Mel:\n";

            for (float value : logMel)
            {
                std::cout << value << " ";
            }

            std::cout << "\n";
        }

        //--------------------------------------------------
        // Compute MFCC coefficients using the DCT.
        //--------------------------------------------------
        auto coeffs =
            DCT::compute(
                logMel,
                numMFCC_);

        //--------------------------------------------------
        // Apply cepstral liftering.
        //--------------------------------------------------
        coeffs =
            Lifter::apply(coeffs);

        mfcc.push_back(coeffs);
    }

    //------------------------------------------------------
    // Normalize coefficients across frames.
    //------------------------------------------------------
    mfcc =
        CMN::apply(mfcc);

    //------------------------------------------------------
    // Compute first-order derivatives.
    //------------------------------------------------------
    auto delta =
        Delta::compute(mfcc);

    //------------------------------------------------------
    // Compute second-order derivatives.
    //------------------------------------------------------
    auto deltaDelta =
        DeltaDelta::compute(delta);

    //------------------------------------------------------
    // Return all extracted features.
    //------------------------------------------------------
    return FeatureVector(
        mfcc,
        delta,
        deltaDelta);
}

} // namespace mfcc