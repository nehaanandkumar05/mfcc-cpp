#include "mfcc/pre_emphasis.hpp"

namespace mfcc
{

//----------------------------------------------------------
// Pre-Emphasis Filter
//----------------------------------------------------------
//
// The pre-emphasis filter boosts the high-frequency components
// of a speech signal. This compensates for the natural
// attenuation of high frequencies during speech production and
// improves the robustness of subsequent feature extraction.
//
// The filter is defined as:
//
//     y[n] = x[n] - α · x[n-1]
//
// where:
//     x[n] = input sample
//     y[n] = output sample
//     α    = pre-emphasis coefficient (typically 0.95–0.97)
//
// The first sample is copied unchanged because there is no
// previous sample available.
//----------------------------------------------------------

std::vector<float>
PreEmphasis::apply(
    const std::vector<float>& signal,
    float alpha)
{
    // Return an empty vector if the input signal is empty.
    if (signal.empty())
        return {};

    std::vector<float> output(signal.size());

    // Preserve the first sample.
    output[0] = signal[0];

    // Apply the pre-emphasis filter to the remaining samples.
    for (size_t i = 1; i < signal.size(); i++)
    {
        output[i] =
            signal[i]
            - alpha * signal[i - 1];
    }

    return output;
}

} // namespace mfcc