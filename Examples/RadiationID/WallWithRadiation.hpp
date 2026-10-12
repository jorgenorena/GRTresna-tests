#ifndef WALLWITHRADIATION_HPP_
#define WALLWITHRADIATION_HPP_
#include "ScalarField.hpp"

// Initially constant radiation potential, hence zero radiation momentum source.
// No additional elliptic unknown is needed. Scalar energy uses the current psi.
class WallWithRadiation : public ScalarField
{
  public:
    using ScalarField::ScalarField;
    emtensor_t compute_emtensor(const IntVect iv, const RealVect &dx,
                               FArrayBox &vars) const
    {
        auto out = ScalarField::compute_emtensor(iv, dx, vars);
        out.rho += m_matter_params.radiation_rho0;
        return out;
    }
};
#endif
