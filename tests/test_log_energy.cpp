#include <iomanip>
#include <iostream>
#include <vector>

#include "mfcc/log_energy.hpp"

int main()
{
    std::vector<float> melEnergies =
    {
        10.0f,
        5.0f,
        2.0f,
        1.0f,
        0.5f,
        0.1f,
        0.01f,
        0.0f
    };

    auto logEnergies =
        mfcc::LogEnergy::compute(melEnergies);

    std::cout
        << "===== Log Mel Energies =====\n\n";

    std::cout
        << std::fixed
        << std::setprecision(6);

    for (size_t i = 0; i < logEnergies.size(); i++)
    {
        std::cout
            << "Filter "
            << std::setw(2)
            << i + 1
            << " : "
            << logEnergies[i]
            << '\n';
    }

    return 0;
}