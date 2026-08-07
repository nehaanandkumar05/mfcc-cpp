#include "mfcc/wav.hpp"

#include <cstdint>
#include <fstream>
#include <stdexcept>

namespace mfcc
{

//----------------------------------------------------------
// WAV File Reader
//----------------------------------------------------------
//
// This file provides functionality for reading 16-bit PCM
// mono WAV audio files.
//
// The reader:
//
// 1. Opens the WAV file.
// 2. Validates the RIFF/WAVE headers.
// 3. Reads the format ("fmt ") chunk.
// 4. Locates the audio ("data") chunk.
// 5. Verifies that the audio is:
//
//      - PCM encoded
//      - 16-bit
//      - Mono
//
// 6. Converts each sample from signed 16-bit integers to
//    normalized floating-point values in the range:
//
//          [-1.0, 1.0)
//
// These floating-point samples can then be used directly by
// the MFCC extraction pipeline.
//----------------------------------------------------------

std::vector<float> Wav::read(
    const std::string& filename,
    int& sampleRate)
{
    //------------------------------------------------------
    // Open the WAV file in binary mode.
    //------------------------------------------------------
    std::ifstream file(filename, std::ios::binary);

    if (!file)
    {
        throw std::runtime_error("Cannot open WAV file.");
    }

    //------------------------------------------------------
    // Read and validate the RIFF header.
    //------------------------------------------------------
    char chunkId[4];
    file.read(chunkId, 4);

    if (std::string(chunkId, 4) != "RIFF")
    {
        throw std::runtime_error("Invalid WAV file.");
    }

    // Skip the RIFF chunk size.
    file.ignore(4);

    //------------------------------------------------------
    // Verify the WAVE format identifier.
    //------------------------------------------------------
    char format[4];
    file.read(format, 4);

    if (std::string(format, 4) != "WAVE")
    {
        throw std::runtime_error("Invalid WAV format.");
    }

    //------------------------------------------------------
    // Variables describing the audio format.
    //------------------------------------------------------
    char subchunkId[4];
    uint32_t subchunkSize;

    uint16_t audioFormat = 0;
    uint16_t numChannels = 0;
    uint16_t bitsPerSample = 0;
    uint32_t dataSize = 0;

    //------------------------------------------------------
    // Search for the "fmt " and "data" chunks.
    //------------------------------------------------------
    while (file.read(subchunkId, 4))
    {
        file.read(reinterpret_cast<char*>(&subchunkSize), 4);

        std::string id(subchunkId, 4);

        if (id == "fmt ")
        {
            file.read(reinterpret_cast<char*>(&audioFormat), 2);
            file.read(reinterpret_cast<char*>(&numChannels), 2);
            file.read(reinterpret_cast<char*>(&sampleRate), 4);

            file.ignore(6);

            file.read(reinterpret_cast<char*>(&bitsPerSample), 2);

            if (subchunkSize > 16)
            {
                file.ignore(subchunkSize - 16);
            }
        }
        else if (id == "data")
        {
            dataSize = subchunkSize;
            break;
        }
        else
        {
            file.ignore(subchunkSize);
        }
    }

    //------------------------------------------------------
    // Validate the audio format.
    //------------------------------------------------------

    if (audioFormat != 1)
    {
        throw std::runtime_error("Only PCM WAV supported.");
    }

    if (bitsPerSample != 16)
    {
        throw std::runtime_error("Only 16-bit WAV supported.");
    }

    if (numChannels != 1)
    {
        throw std::runtime_error("Only mono WAV supported.");
    }

    //------------------------------------------------------
    // Read and normalize the audio samples.
    //------------------------------------------------------

    int numSamples = dataSize / sizeof(int16_t);

    std::vector<float> samples(numSamples);

    for (int i = 0; i < numSamples; ++i)
    {
        int16_t value;

        file.read(reinterpret_cast<char*>(&value), sizeof(int16_t));

        samples[i] = value / 32768.0f;
    }

    return samples;
}

} // namespace mfcc