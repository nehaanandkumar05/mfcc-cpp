#include <iostream>
#include <vector>

#include "mfcc/window.hpp"

int main()
{
    std::vector<float> frame =
    {
        2,
        3,
        1,
        0,
        -1,
        -2,
        -1,
        0
    };

    auto window = mfcc::Window::hamming(frame.size());

    mfcc::Window::apply(frame, window);

    std::cout << "Hamming Window Test\n\n";

    for(size_t i = 0; i < frame.size(); i++)
    {
        std::cout << "Sample "
                  << i
                  << " : "
                  << frame[i]
                  << std::endl;
    }

    return 0;
}