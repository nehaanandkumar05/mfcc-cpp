#include "mfcc/audio_frame.hpp"

namespace mfcc
{

//----------------------------------------------------------
// Audio Framing
//----------------------------------------------------------
//
// Speech is assumed to be approximately stationary over short
// durations (typically 20–30 ms). Therefore, the input signal
// is divided into overlapping frames before feature extraction.
//
// Each frame is extracted using:
//
//   • Frame Length : Number of samples per frame
//   • Frame Shift  : Number of samples between consecutive frames
//
// Example:
//
// Signal:
// |----------------------------------------------|
//
// Frame 1:
// |==========|
//
// Frame 2:
//      |==========|
//
// Frame 3:
//           |==========|
//
//----------------------------------------------------------

std::vector<std::vector<float>>
AudioFrame::split(
    const std::vector<float>& signal,
    int sampleRate,
    float frameLengthMs,
    float frameShiftMs)
{
    // Convert frame duration from milliseconds to samples.
    int frameLength =
        static_cast<int>(
            sampleRate * frameLengthMs / 1000.0f);

    // Convert frame shift (hop size) from milliseconds to samples.
    int frameShift =
        static_cast<int>(
            sampleRate * frameShiftMs / 1000.0f);

    std::vector<std::vector<float>> frames;

    // Extract overlapping frames from the input signal.
    for (size_t start = 0;
         start + frameLength <= signal.size();
         start += frameShift)
    {
        std::vector<float> frame;

        // Copy one frame of audio samples.
        frame.insert(
            frame.end(),
            signal.begin() + start,
            signal.begin() + start + frameLength);

        frames.push_back(frame);
    }

    return frames;
}

} // namespace mfcc