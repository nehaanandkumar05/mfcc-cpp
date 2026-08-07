#include <iostream>
#include <vector>
#include <cmath>

#include "mfcc/mfcc.hpp"
#include "mfcc/feature_vector.hpp"

using namespace mfcc;

int main()
{
    const int sampleRate = 16000;

    std::vector<float> signal(sampleRate);

    for (size_t i = 0; i < signal.size(); ++i)
    {
        signal[i] =
            static_cast<float>(
                sin(2.0 * 3.141592653589793 * 440.0 * i / sampleRate));
    }

    int numMFCC = 13;

    // New constructor
    MFCC extractor(
        sampleRate,
        25.0f,
        10.0f,
        numMFCC);

    FeatureVector features =
        extractor.extract(signal);

    std::cout << "Frames: "
              << features.mfcc.size()
              << std::endl;

    std::cout << "MFCCs/frame: "
              << features.mfcc[0].size()
              << std::endl;

    for (size_t i = 0; i < features.mfcc[0].size(); ++i)
    {
        std::cout
            << "C[" << i << "] = "
            << features.mfcc[0][i]
            << std::endl;
    }

    return 0;
}