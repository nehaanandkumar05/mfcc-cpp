#ifndef MFCC_SPECTRUM_HPP
#define MFCC_SPECTRUM_HPP

#include <complex>
#include <vector>

namespace mfcc
{

/**
 * @brief Power spectrum computation utility.
 *
 * Converts the complex-valued FFT output into a power spectrum.
 * The power spectrum represents the energy present at each
 * frequency bin and serves as the input to the Mel filter bank.
 */
class Spectrum
{
public:

    /**
     * @brief Computes the power spectrum from an FFT result.
     *
     * The power at each frequency bin is computed as:
     *
     *     |X(k)|² = Re(X(k))² + Im(X(k))²
     *
     * Only the non-redundant half of the FFT spectrum is returned,
     * since the FFT of a real-valued signal is symmetric.
     *
     * @param fft Complex FFT output.
     * @return Power spectrum.
     */
    static std::vector<float> compute(
        const std::vector<std::complex<float>>& fft);
};

} // namespace mfcc

#endif // MFCC_SPECTRUM_HPP