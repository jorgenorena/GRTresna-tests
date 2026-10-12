#ifndef INITIALDATAOUTPUT_HPP_
#define INITIALDATAOUTPUT_HPP_
#include "CH_HDF5.H"
#include "FArrayBox.H"

// Optional matter-specific checkpoint fields and provenance. Existing matter
// models retain their output byte values and component layout by default.
template <class matter_t> struct InitialDataOutput
{
#ifdef CH_USE_HDF5
    template <class params_t>
    static void add_header(HDF5HeaderData &, const params_t &, double, double) {}
#endif
    template <class params_t>
    static void set_matter_fields(FArrayBox &, const params_t &) {}
};
#endif
