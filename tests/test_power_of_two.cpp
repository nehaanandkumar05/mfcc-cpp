#include <iostream>

#include "mfcc/fft.hpp"

int main()
{
    for (int i = 0; i <= 16; i++)
    {
        std::cout
            << i
            << " : "
            << mfcc::FFT::isPowerOfTwo(i)
            << std::endl;
    }

    return 0;
}