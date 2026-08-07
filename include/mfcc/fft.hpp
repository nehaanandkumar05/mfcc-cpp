#ifndef MFCC_FFT_HPP
#define MFCC_FFT_HPP

#include <complex>
#include <vector>

namespace mfcc
{

/**
 * @brief Fast Fourier Transform (FFT) utility.
 *
 * Provides an iterative radix-2 Cooley-Tukey FFT implementation
 * for converting a time-domain signal into its frequency-domain
 * representation.
 */
class FFT
{
public:

    /**
     * @brief Computes the FFT of a real-valued signal.
     *
     * @param signal Input signal. The length must be a power of two.
     * @return Complex FFT spectrum.
     */
    static std::vector<std::complex<float>> compute(
    const std::vector<float>& signal);

    /**
     * @brief Checks whether a number is a power of two.
     *
     * @param n Input value.
     * @return True if n is a power of two.
     */
    static bool isPowerOfTwo(unsigned int n);

    /**
     * @brief Returns the smallest power of two greater than or equal to n.
     *
     * @param n Input value.
     * @return Next power of two.
     */
    static unsigned int nextPowerOfTwo(unsigned int n);

private:

    /**
     * @brief Reverses the lowest specified number of bits.
     *
     * Used internally during the FFT bit-reversal permutation.
     */
    static unsigned int reverseBits(
        unsigned int value,
        unsigned int bits);
};

} // namespace mfcc

#endif