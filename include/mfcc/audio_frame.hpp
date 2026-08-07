#ifndef MFCC_AUDIO_FRAME_HPP
#define MFCC_AUDIO_FRAME_HPP

#include <vector>

namespace mfcc
{

/**
 * @brief Audio framing utility.
 *
 * Splits a continuous audio signal into overlapping frames
 * of fixed duration. Each frame is processed independently
 * during MFCC extraction.
 *
 * Typical values are:
 * - Frame length: 25 ms
 * - Frame shift: 10 ms
 */
class AudioFrame
{
public:

    /**
     * @brief Splits an audio signal into overlapping frames.
     *
     * Frames that extend beyond the end of the signal are
     * zero-padded to maintain a constant frame size.
     *
     * @param samples Input audio samples.
     * @param sampleRate Audio sample rate in Hz.
     * @param frameLengthMs Frame length in milliseconds.
     * @param frameShiftMs Frame shift (hop size) in milliseconds.
     * @return Vector containing all audio frames.
     */
    static std::vector<std::vector<float>> split(
        const std::vector<float>& samples,
        int sampleRate,
        float frameLengthMs,
        float frameShiftMs);
};

} // namespace mfcc

#endif // MFCC_AUDIO_FRAME_HPP