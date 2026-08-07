#include <iostream>
#include <vector>

#include "mfcc/fft.hpp"
#include "mfcc/spectrum.hpp"

int main()
{
    std::vector<float> signal =
    {
        1,2,3,4
    };

    auto fft = mfcc::FFT::compute(signal);

    auto power = mfcc::Spectrum::compute(fft);

    std::cout << "Power Spectrum\n\n";

    for (size_t i = 0; i < power.size(); i++)
    {
        std::cout
            << "P[" << i << "] = "
            << power[i]
            << std::endl;
    }

    return 0;
}