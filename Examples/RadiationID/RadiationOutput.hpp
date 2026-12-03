#ifndef RADIATIONOUTPUT_HPP_
#define RADIATIONOUTPUT_HPP_
#include "WallWithRadiation.hpp"
#include "InitialDataOutput.hpp"
#include "GRChomboVariables.hpp"
#include <cmath>

// Specialization is visible before GRSolver instantiates its exporter.
template <> struct InitialDataOutput<WallWithRadiation>
{
#ifdef CH_USE_HDF5
    template <class params_t>
    static void add_header(HDF5HeaderData &h, const params_t &p,
                           double ham, double mom)
    {
        const auto &m = p.matter_params;
        if (!(std::isfinite(ham) && std::isfinite(mom) && ham >= 0. && mom >= 0. &&
              ham <= m.initial_data_residual_tolerance && mom <= m.initial_data_residual_tolerance))
            MayDay::Error("RadiationID fresh final constraints exceed the export tolerance");
        h.m_int["radiation_handoff_schema"] = 1;
        h.m_int["radiation_enabled"] = 1;
        h.m_int["initial_wall_enabled"] = m.wall_enabled;
        h.m_string["initial_data_method"] = "CTTKHybrid-local-K-expanding";
        h.m_string["initial_data_source"] = "GRTresna-RadiationID";
        h.m_string["initial_wall_profile"] = m.wall_profile;
        h.m_real["radiation_rho0"] = m.radiation_rho0;
        h.m_real["radiation_kappa"] = m.radiation_kappa;
        h.m_real["radiation_t0"] = m.radiation_t0;
        h.m_real["radiation_H0"] = m.H0();
        h.m_real["radiation_Pi0"] = m.Pi_rad0();
        h.m_real["G_Newton"] = p.base_params.G_Newton;
        h.m_real["wall_v"] = m.v;
        h.m_real["wall_lambda"] = m.lambda;
        h.m_real["wall_q"] = m.q;
        h.m_real["wall_Ro"] = m.Ro;
        h.m_real["wall_thickness"] = m.thickness;
        h.m_real["initial_sign_of_K"] = p.method_params.sign_of_K;
        h.m_real["initial_psi_asymptotic"] = p.method_params.regularised_part_psi;
        h.m_real["initial_Ham_error_percent"] = ham;
        h.m_real["initial_Mom_error_percent"] = mom;
        h.m_real["initial_residual_tolerance_percent"] = m.initial_data_residual_tolerance;
        for (int d = 0; d < SpaceDim; ++d)
        {
            const auto suffix = std::to_string(d);
            h.m_int["initial_N_" + suffix] = p.grid_params.nCells[d];
            h.m_int["initial_periodic_" + suffix] = p.grid_params.periodic[d];
            h.m_int["initial_lo_boundary_" + suffix] = p.grid_params.boundary_params.lo_boundary[d];
            h.m_int["initial_hi_boundary_" + suffix] = p.grid_params.boundary_params.hi_boundary[d];
            h.m_real["initial_L_" + suffix] = p.grid_params.domainLength[d];
            h.m_real["initial_center_" + suffix] = p.grid_params.center[d];
        }
    }
#endif
    template <class params_t>
    static void set_matter_fields(FArrayBox &out, const params_t &p)
    {
        out.setVal(0., c_psi_rad);
        out.setVal(p.matter_params.Pi_rad0(), c_Pi_rad);
    }
};
#endif
