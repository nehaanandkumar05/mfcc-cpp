#include "mfcc/feature_vector.hpp"

#include <fstream>
#include <stdexcept>

namespace mfcc
{

//----------------------------------------------------------
// Export MFCC feature vectors to CSV.
//----------------------------------------------------------

void FeatureVector::saveCSV(const std::string& filename) const
{
    std::ofstream file(filename);

    if (!file)
    {
        throw std::runtime_error(
            "Cannot create CSV file.");
    }

    if (mfcc.empty())
    {
        throw std::runtime_error(
            "Feature vector is empty.");
    }

    //------------------------------------------------------
    // CSV Header
    //------------------------------------------------------

    file << "Frame";

    for (size_t i = 0; i < mfcc[0].size(); ++i)
    {
        file << ",C" << i;
    }

    file << "\n";

    //------------------------------------------------------
    // Write MFCC coefficients
    //------------------------------------------------------

    for (size_t frame = 0; frame < mfcc.size(); ++frame)
    {
        file << frame;

        for (float value : mfcc[frame])
        {
            file << "," << value;
        }

        file << "\n";
    }
}

} // namespace mfcc