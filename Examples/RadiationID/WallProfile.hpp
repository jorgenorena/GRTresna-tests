#ifndef RADIATIONID_WALLPROFILE_HPP_
#define RADIATIONID_WALLPROFILE_HPP_
#include <cmath>

namespace RadiationIDWallProfile
{
// The default retains the original operation order. The optional even profile
// has zero derivative at r=0, the same zero at r=R, and the same exterior limit.
// Its slope at R is tanh(2R/thickness)/thickness; it is a new initial-data family.
inline double value(double r, double radius, double thickness, bool smooth_center)
{
    const double original = std::tanh((1.0 / thickness) * (r - radius));
    if (!smooth_center)
        return original;
    return 1.0 + (original - std::tanh((1.0 / thickness) * (r + radius))) /
                     std::tanh(2.0 * radius / thickness);
}
} // namespace RadiationIDWallProfile
#endif
