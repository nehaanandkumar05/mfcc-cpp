#include <iostream>
#include <vector>

#include "mfcc/pre_emphasis.hpp"

int main()
{
    std::vector<float> signal =
    {
        100,
        120,
        140,
        160,
        180
    };

    auto output =
        mfcc::PreEmphasis::apply(signal);

    std::cout << "Pre-emphasis Test\n\n";

    for(size_t i = 0; i < output.size(); i++)
    {
        std::cout
            << "Sample "
            << i
            << " : "
            << output[i]
            << std::endl;
    }

    return 0;
}