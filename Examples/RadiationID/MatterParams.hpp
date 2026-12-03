/* GRTresna
 * Copyright 2024 The GRTL Collaboration.
 * Please refer to LICENSE in GRTresna's root directory.
 */

#ifndef MATTERPARAMS_HPP_
#define MATTERPARAMS_HPP_

#include "GRParmParse.hpp"
#include "REAL.H"
#include "DomainWallPotential.hpp"
#include <string>

namespace MatterParams
{

struct params_t
{
    Real v;
    Real lambda;
    Real thickness;
    Real Ro;
    Real q = 0.0;
    Real phi_true;
    Real phi_false;
    Real radiation_rho0, radiation_kappa, radiation_t0, G_Newton;
    Real initial_data_residual_tolerance;
    bool wall_enabled;
    std::string wall_profile;
    Real H0() const { return std::sqrt(8. * M_PI * G_Newton * radiation_rho0 / 3.); }
    Real Pi_rad0() const { return std::pow(4. * radiation_rho0 / (3. * radiation_kappa), 0.25); }
};

inline void read_params(GRParmParse &pp, params_t &matter_params)
{
    pp.load("wall_enabled", matter_params.wall_enabled, true);
    pp.load("wall_profile", matter_params.wall_profile, std::string("tanh"));
    if (matter_params.wall_profile != "tanh" && matter_params.wall_profile != "even_tanh")
        MayDay::Error("RadiationID wall_profile must be tanh or even_tanh");
    pp.get("radiation_rho0", matter_params.radiation_rho0);
    pp.load("radiation_kappa", matter_params.radiation_kappa, 1.);
    pp.load("radiation_t0", matter_params.radiation_t0, 0.);
    pp.load("G_Newton", matter_params.G_Newton, 1.);
    pp.load("initial_data_residual_tolerance", matter_params.initial_data_residual_tolerance, 1.e-5);
    if (!(std::isfinite(matter_params.radiation_rho0) && matter_params.radiation_rho0 > 0. &&
          std::isfinite(matter_params.radiation_kappa) && matter_params.radiation_kappa > 0. &&
          std::isfinite(matter_params.G_Newton) && matter_params.G_Newton > 0. &&
          matter_params.radiation_t0 == 0. &&
          std::isfinite(matter_params.initial_data_residual_tolerance) &&
          matter_params.initial_data_residual_tolerance > 0. &&
          std::isfinite(matter_params.H0()) && std::isfinite(matter_params.Pi_rad0()) && matter_params.Pi_rad0() > 0.))
        MayDay::Error("RadiationID requires positive finite rho0, kappa, G, residual tolerance and t0=0");
    int sign, max_level;
    Real psi, bh1, bh2;
    pp.load("sign_of_K", sign, 1);
    pp.get("max_level", max_level);
    pp.load("regularised_part_psi", psi, 1.);
    pp.load("bh1_bare_mass", bh1, 0.);
    pp.load("bh2_bare_mass", bh2, 0.);
    if (sign != -1) MayDay::Error("RadiationID requires expanding sign_of_K=-1");
    if (max_level != 0 || psi != 1. || bh1 != 0. || bh2 != 0. || pp.contains("input_filename"))
        MayDay::Error("Pass D requires fresh uniform data, asymptotic psi=1 and no punctures");
    if (matter_params.wall_enabled && matter_params.G_Newton != 1.)
        MayDay::Error("The existing wall compactness calibration requires G_Newton=1");
    Real compactness_o_Ro;
    pp.get("compactness_o_Ro", compactness_o_Ro);
    pp.get("thickness", matter_params.thickness);
    pp.get("Ro", matter_params.Ro);
    pp.load("q", matter_params.q, 0.0);
    if (!(std::isfinite(compactness_o_Ro) && compactness_o_Ro > 0.0 &&
          std::isfinite(matter_params.thickness) && matter_params.thickness > 0.0 &&
          std::isfinite(matter_params.Ro) && matter_params.Ro > 0.0))
        MayDay::Error("DW requires positive finite thickness, Ro and compactness_o_Ro");
    if (matter_params.wall_profile == "even_tanh" &&
        !(std::tanh(2.0 * matter_params.Ro / matter_params.thickness) > 0.0))
        MayDay::Error("RadiationID even_tanh normalization underflow");

    matter_params.v = sqrt((3.0/32.0/M_PI)*compactness_o_Ro*matter_params.thickness);
    matter_params.lambda = 2.0/(matter_params.v*matter_params.v)/(matter_params.thickness*matter_params.thickness);
    matter_params.phi_true = DomainWallPotential::true_vacuum(
        matter_params.v, matter_params.lambda, matter_params.q);
    matter_params.phi_false = DomainWallPotential::false_vacuum(
        matter_params.v, matter_params.phi_true);
    pout() << "DW potential: q=" << matter_params.q
           << " phi_true=" << matter_params.phi_true
           << " phi_false=" << matter_params.phi_false << std::endl;
}

}; // namespace MatterParams

#endif
