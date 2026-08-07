#include "mfcc/window.hpp"

#include <cmath>
#include <stdexcept>

namespace mfcc
{

//----------------------------------------------------------
// Window Functions
//----------------------------------------------------------
//
// This file implements window functions used during MFCC
// extraction.
//
// Before performing the FFT, each audio frame is multiplied
// by a window function to reduce spectral leakage caused by
// the assumption that the finite frame repeats periodically.
//
// Currently supported:
//
//   • Hamming window
//   • Hann window
//
// The generated window coefficients can be applied to any
// frame using Window::apply().
//----------------------------------------------------------

//----------------------------------------------------------
// Generates a Hamming window.
//
// Formula:
//
//      w[n] = 0.54 - 0.46 cos(2πn / (N-1))
//
// The Hamming window preserves signal energy while reducing
// spectral leakage. It is the most commonly used window for
// MFCC extraction.
//----------------------------------------------------------
std::vector<float> Window::hamming(int N)
{
    std::vector<float> window(N);

    constexpr float PI = 3.14159265358979323846f;

    for (int n = 0; n < N; n++)
    {
        window[n] =
            0.54f -
            0.46f *
            std::cos(
                (2.0f * PI * n) /
                (N - 1));
    }

    return window;
}

//----------------------------------------------------------
// Generates a Hann window.
//
// Formula:
//
//      w[n] = 0.5 (1 − cos(2πn / (N−1)))
//
// The Hann window provides slightly stronger attenuation at
// the frame boundaries than the Hamming window and is often
// used in spectral analysis.
//----------------------------------------------------------
std::vector<float> Window::hann(int N)
{
    std::vector<float> window(N);

    constexpr float PI = 3.14159265358979323846f;

    for (int n = 0; n < N; n++)
    {
        window[n] =
            0.5f *
            (1.0f -
             std::cos(
                 (2.0f * PI * n) /
                 (N - 1)));
    }

    return window;
}

//----------------------------------------------------------
// Applies a window to an audio frame.
//
// Each sample is multiplied by the corresponding window
// coefficient:
//
//      output[n] = frame[n] × window[n]
//
// This operation tapers the beginning and end of the frame,
// reducing discontinuities before the FFT.
//----------------------------------------------------------
void Window::apply(
    std::vector<float>& frame,
    const std::vector<float>& window)
{
    // Ensure both vectors have the same length.
    if (frame.size() != window.size())
    {
        throw std::runtime_error(
            "Window size and frame size must match.");
    }

    // Apply the window coefficient to each sample.
    for (size_t i = 0; i < frame.size(); i++)
    {
        frame[i] *= window[i];
    }
}

} // namespace mfcc