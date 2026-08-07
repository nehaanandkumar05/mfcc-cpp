#ifndef MFCC_WAV_HPP
#define MFCC_WAV_HPP

#include <string>
#include <vector>

namespace mfcc
{

/**
 * @brief Utility class for reading WAV audio files.
 *
 * Supports reading uncompressed 16-bit PCM mono WAV files and
 * returns the audio samples normalized to the range [-1.0, 1.0).
 */
class Wav
{
public:

    /**
     * @brief Reads a WAV file.
     *
     * @param filename Path to the WAV file.
     * @param sampleRate Output parameter receiving the sample rate.
     * @return Audio samples normalized to the range [-1.0, 1.0).
     *
     * @throws std::runtime_error if the file cannot be opened or
     *         the format is unsupported.
     */
    static std::vector<float> read(
        const std::string& filename,
        int& sampleRate);
};

} // namespace mfcc

#endif // MFCC_WAV_HPP