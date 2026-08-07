#include <iostream>
#include <vector>
#include <complex>

#include "mfcc/fft.hpp"

int main()
{
    std::vector<float> signal =
{
    1, 2, 3, 4,
    5, 6, 7, 8
};

    auto X = mfcc::FFT::compute(signal);

    for (size_t i = 0; i < X.size(); i++)
    {
        std::cout
            << "X[" << i << "] = "
            << X[i].real()
            << " + j"
            << X[i].imag()
            << std::endl;
    }

    return 0;
}