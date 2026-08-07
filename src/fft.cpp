#include "mfcc/fft.hpp"

#include <cmath>
#include <complex>
#include <stdexcept>
#include <utility>

namespace mfcc
{

//----------------------------------------------------------
// Fast Fourier Transform (FFT)
//----------------------------------------------------------
//
// This file implements an iterative radix-2 Cooley-Tukey FFT
// algorithm.
//
// The FFT converts a time-domain signal into its
// frequency-domain representation, allowing analysis of the
// signal's frequency components.
//
// The implementation consists of:
//
// 1. Input validation
// 2. Bit-reversal permutation
// 3. Butterfly computations across multiple stages
//
// The input length must be a power of two.
//----------------------------------------------------------

//----------------------------------------------------------
// Checks whether a number is a power of two.
//----------------------------------------------------------
bool FFT::isPowerOfTwo(unsigned int n)
{
    if (n == 0)
        return false;

    return (n & (n - 1)) == 0;
}

//----------------------------------------------------------
// Returns the smallest power of two greater than or equal
// to the given value.
//----------------------------------------------------------
unsigned int FFT::nextPowerOfTwo(unsigned int n)
{
    if (n == 0)
        return 1;

    unsigned int power = 1;

    while (power < n)
        power <<= 1;

    return power;
}

//----------------------------------------------------------
// Reverses the lowest 'bits' bits of an integer.
//
// Used during the bit-reversal permutation step of the FFT.
//----------------------------------------------------------
unsigned int FFT::reverseBits(
    unsigned int value,
    unsigned int bits)
{
    unsigned int reversed = 0;

    for (unsigned int i = 0; i < bits; i++)
    {
        reversed <<= 1;
        reversed |= (value & 1);
        value >>= 1;
    }

    return reversed;
}

//----------------------------------------------------------
// Computes the Fast Fourier Transform (FFT) of a real-valued
// input signal.
//
// The implementation uses the iterative radix-2
// Cooley-Tukey algorithm.
//----------------------------------------------------------
std::vector<std::complex<float>>
FFT::compute(const std::vector<float>& signal)
{
    // The FFT requires the input length to be a power of two.
    if (!isPowerOfTwo(signal.size()))
    {
        throw std::invalid_argument(
            "FFT input size must be a power of two.");
    }

    constexpr float PI =
        3.14159265358979323846f;

    const int N =
        static_cast<int>(signal.size());

    const int stages =
        static_cast<int>(std::log2(N));

    //------------------------------------------------------
    // Copy the real-valued input into a complex vector.
    // The imaginary part is initialized to zero.
    //------------------------------------------------------
    std::vector<std::complex<float>> X(N);

    for (int i = 0; i < N; i++)
    {
        X[i] = std::complex<float>(
            signal[i],
            0.0f);
    }

    //------------------------------------------------------
    // Bit-reversal permutation.
    //
    // Rearranges the input into the order required by the
    // iterative FFT algorithm.
    //------------------------------------------------------
    for (int i = 0; i < N; i++)
    {
        int j = reverseBits(i, stages);

        if (j > i)
        {
            std::swap(X[i], X[j]);
        }
    }

    //------------------------------------------------------
    // FFT butterfly computation.
    //
    // Each stage doubles the size of the processed blocks.
    //------------------------------------------------------
    for (int stage = 1; stage <= stages; stage++)
    {
        int m = 1 << stage;
        int half = m / 2;

        // Principal twiddle factor for this stage.
        float angle = -2.0f * PI / m;

        std::complex<float> wm(
            std::cos(angle),
            std::sin(angle));

        for (int k = 0; k < N; k += m)
        {
            std::complex<float> w(
                1.0f,
                0.0f);

            // Butterfly operations within the block.
            for (int j = 0; j < half; j++)
            {
                std::complex<float> t =
                    w * X[k + j + half];

                std::complex<float> u =
                    X[k + j];

                X[k + j] = u + t;
                X[k + j + half] = u - t;

                // Update the twiddle factor.
                w *= wm;
            }
        }
    }

    return X;
}

} // namespace mfcc