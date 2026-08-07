#include "mfcc/log_energy.hpp"

#include <algorithm>
#include <cmath>

namespace mfcc
{

std::vector<float> LogEnergy::compute(
    const std::vector<float>& melEnergies,
    float epsilon)
{
    std::vector<float> logEnergies;

    logEnergies.reserve(melEnergies.size());

    for (float energy : melEnergies)
    {
        energy = std::max(energy, epsilon);

        logEnergies.push_back(
            std::log(energy));
    }

    return logEnergies;
}

} // namespace mfcc