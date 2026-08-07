#include "mfcc/lifter.hpp"

#include <iostream>
#include <vector>

int main()
{
    std::vector<float> mfcc =
    {
        1.0f,
        2.0f,
        3.0f,
        4.0f,
        5.0f,
        6.0f,
        7.0f,
        8.0f,
        9.0f,
        10.0f,
        11.0f,
        12.0f,
        13.0f
    };

    auto lifted = mfcc::Lifter::apply(mfcc);

    std::cout << "Lifted MFCC\n";

    for (size_t i = 0; i < lifted.size(); ++i)
    {
        std::cout
            << "C[" << i << "] = "
            << lifted[i]
            << '\n';
    }

    return 0;
}