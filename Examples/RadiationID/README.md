# Fresh expanding wall plus radiation initial data (Pass D)

This example extends the existing **CTTKHybrid** initial-data family with initially
uniform, comoving `P(X)=radiation_kappa*X^2` radiation, where
`X=(Pi_rad^2-D_i psi_rad D^i psi_rad)/2`. It adds `radiation_rho0` to the canonical
wall density at every evaluation of the elliptic source and leaves its momentum
source unchanged. The checked `DW_flat` potential/profile, including optional
`q`, are reused. No extra elliptic unknowns or CMC solve are introduced.

Specify `radiation_rho0 > 0` and `radiation_kappa > 0`. The example derives
`H0=sqrt(8*pi*G_Newton*rho0/3)` and `Pi_rad0=(4*rho0/(3*kappa))^(1/4)`.
It requires fresh uniform data, `sign_of_K=-1`, `regularised_part_psi=1`, no
punctures, and `radiation_t0=0`. The wall compactness calibration retains `G=1`.
The default octant uses reflection at the lower faces and cubic extrapolation
for exported outer ghosts. `wall_enabled=0` sets the scalar to its true vacuum;
use periodic boundaries for the exact homogeneous check.

`K=-sqrt(24*pi*G*(rho_wall+rho0))` is local and generally differs from `-3H0`
near the wall. The exterior approaches `-3H0`. This initial-data prescription is
recorded as `CTTKHybrid-local-K-expanding`; it is not CMC.

The example-local output table appends `psi_rad`, `Pi_rad` at indices 27, 28,
both with even reflection parity. The shared default exporter remains at 27
fields in `DW_flat`. Output includes radiation, potential, domain and method
metadata. Final constraints are recomputed after the last nonlinear correction;
`initial_data_residual_tolerance` is a **percent** bound on each solver norm
ratio (default `1e-5`). A failed gate aborts before creating the final HDF5 file.
This algebraic gate does not bound independent finite-difference constraints.

Build in the configured Nix/Chombo environment with:

```sh
make -j8 DEBUG=FALSE OPT=HIGH USE_SETVAL=TRUE example
mpirun -np 4 ./Main_RadiationID3d_ch.Linux.64.mpicxx.gfortran.OPTHIGH.MPI.OPENMPCC.ex params.txt
```

Use a fresh output directory for each run and treat nonzero exit status as a
failure even if diagnostic files exist. Import accepted files with
`GRChombo-tests/Examples/RadiationHandoff` at zero evolution steps. A legacy
27-field file cannot be promoted to this format by ignoring names or appending
radiation; the geometry must be solved afresh.

The validation recipe, independent constraints, controls and TeX report are in
`gr-dw-notes/results/radiation-handoff-pass-d-2026-10-12` in the NGR workspace.
This pass does not validate bubble evolution, cosmological evolution boundaries,
AMR initial data, finite-domain independence or physical thresholds.
