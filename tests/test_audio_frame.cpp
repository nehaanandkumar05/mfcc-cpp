#include <iostream>
#include <vector>

#include "mfcc/audio_frame.hpp"

int main()
{
    std::vector<float> signal;

    for (int i = 0; i < 1000; ++i)
    {
        signal.push_back(static_cast<float>(i));
    }

    const int sampleRate = 16000;
    const float frameLengthMs = 25.0f;
    const float frameShiftMs = 10.0f;

    auto frames = mfcc::AudioFrame::split(
        signal,
        sampleRate,
        frameLengthMs,
        frameShiftMs);

    std::cout << "Total Frames: "
              << frames.size()
              << "\n\n";

    for (size_t i = 0; i < frames.size(); ++i)
    {
        std::cout << "Frame " << i << "\n";
        std::cout << "First Sample : "
                  << frames[i].front() << "\n";
        std::cout << "Last Sample  : "
                  << frames[i].back() << "\n";
        std::cout << "Frame Size   : "
                  << frames[i].size() << "\n\n";
    }

    return 0;
}