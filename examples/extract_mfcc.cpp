#include <iostream>
#include <vector>
#include <exception>

#include "mfcc/config.hpp"
#include "mfcc/feature_vector.hpp"
#include "mfcc/mfcc.hpp"
#include "mfcc/wav.hpp"

using namespace mfcc;

//----------------------------------------------------------
// MFCC Extraction Example
//----------------------------------------------------------
//
// This example demonstrates how to:
//
// 1. Load a WAV file.
// 2. Configure the MFCC extractor.
// 3. Extract MFCC features.
// 4. Display information about the extracted features.
// 5. Save the MFCC coefficients to a CSV file.
//
// The example reads a mono 16-bit PCM WAV file from:
//
//      audio/sample.wav
//
// and allows the user to configure several MFCC parameters
// interactively before feature extraction.
//----------------------------------------------------------

int main()
{
    try
    {
        //------------------------------------------------------
        // Load the audio file.
        //------------------------------------------------------
        int sampleRate = 0;

        std::vector<float> samples =
            Wav::read("audio/sample.wav", sampleRate);

        //------------------------------------------------------
        // Create the MFCC configuration.
        //------------------------------------------------------
        MFCCConfig config;

        config.sampleRate = sampleRate;

        //------------------------------------------------------
        // Read MFCC parameters from the user.
        //------------------------------------------------------
        std::cout << "Frame Length (ms): ";
        std::cin >> config.frameLengthMs;

        std::cout << "Frame Shift (ms): ";
        std::cin >> config.frameShiftMs;

        std::cout << "Number of Mel Filters: ";
        std::cin >> config.numFilters;

        std::cout << "Number of MFCC Coefficients: ";
        std::cin >> config.numMFCC;

        std::cout << "Lifter Value: ";
        std::cin >> config.lifter;

        char choice;

        std::cout << "Use CMN (y/n): ";
        std::cin >> choice;
        config.useCMN = (choice == 'y' || choice == 'Y');

        std::cout << "Use Delta (y/n): ";
        std::cin >> choice;
        config.useDelta = (choice == 'y' || choice == 'Y');

        std::cout << "Use Delta-Delta (y/n): ";
        std::cin >> choice;
        config.useDeltaDelta = (choice == 'y' || choice == 'Y');

        //------------------------------------------------------
        // Create the MFCC extractor.
        //------------------------------------------------------
        MFCC extractor(config);

        //------------------------------------------------------
        // Extract MFCC features.
        //------------------------------------------------------
        FeatureVector features =
            extractor.extract(samples);

        //------------------------------------------------------
        // Display feature information.
        //------------------------------------------------------
        std::cout << "\nFrames: "
                  << features.mfcc.size()
                  << std::endl;

        std::cout << "MFCCs/frame: "
                  << features.mfcc[0].size()
                  << std::endl;

        //------------------------------------------------------
        // Display the first frame.
        //------------------------------------------------------
        std::cout << "\nFirst Frame\n";

        for (size_t i = 0; i < features.mfcc[0].size(); ++i)
        {
            std::cout
                << "C[" << i << "] = "
                << features.mfcc[0][i]
                << std::endl;
        }

        //------------------------------------------------------
        // Save MFCC coefficients.
        //------------------------------------------------------
        features.saveCSV("output/mfcc.csv");

        std::cout
            << "\nMFCC features saved to output/mfcc.csv\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << "\nError: "
                  << e.what()
                  << std::endl;

        return 1;
    }

    return 0;
}