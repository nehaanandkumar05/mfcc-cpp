#include <iomanip>
#include <iostream>
#include <vector>

#include "mfcc/dct.hpp"

int main()
{
    // Example log Mel energies
    std::vector<float> logMelEnergies =
    {
        2.30f,
        1.61f,
        0.69f,
        0.00f,
        -0.69f,
        -2.30f,
        -4.61f,
        -6.91f,
        -8.00f,
        -8.50f,
        -9.10f,
        -9.80f,
        -10.20f,
        -10.50f,
        -10.80f,
        -11.00f,
        -11.20f,
        -11.30f,
        -11.40f,
        -11.50f,
        -11.60f,
        -11.70f,
        -11.80f,
        -11.90f,
        -12.00f,
        -12.10f
    };

    auto mfcc =
        mfcc::DCT::compute(
            logMelEnergies,
            13
        );

    std::cout
        << "===== MFCC Coefficients =====\n\n";

    std::cout
        << std::fixed
        << std::setprecision(6);

    for (size_t i = 0; i < mfcc.size(); i++)
    {
        std::cout
            << "C["
            << i
            << "] = "
            << mfcc[i]
            << '\n';
    }

    return 0;
}