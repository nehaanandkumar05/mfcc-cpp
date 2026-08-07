#ifndef MFCC_WINDOW_HPP
#define MFCC_WINDOW_HPP

#include <vector>

namespace mfcc
{

/**
 * @brief Window function utility.
 *
 * Provides window functions used to reduce spectral leakage
 * before computing the Fast Fourier Transform (FFT).
 *
 * Windowing tapers the beginning and end of each frame to
 * minimize discontinuities at the frame boundaries.
 *
 * Currently supports the Hamming and Hann windows.
 */
class Window
{
public:

    /**
     * @brief Generates a Hamming window.
     *
     * The Hamming window is commonly used in speech processing
     * because it provides good frequency resolution while
     * reducing spectral leakage.
     *
     * @param size Number of samples in the window.
     * @return Hamming window coefficients.
     */
    static std::vector<float> hamming(int size);

    /**
     * @brief Generates a Hann window.
     *
     * The Hann window is another commonly used window function
     * that smoothly tapers both ends of a frame.
     *
     * @param size Number of samples in the window.
     * @return Hann window coefficients.
     */
    static std::vector<float> hann(int size);

    /**
     * @brief Applies a window to an audio frame.
     *
     * Multiplies each sample of the frame by the corresponding
     * window coefficient.
     *
     * @param frame Input frame (modified in place).
     * @param window Window coefficients.
     */
    static void apply(
        std::vector<float>& frame,
        const std::vector<float>& window);
};

} // namespace mfcc

#endif // MFCC_WINDOW_HPP