/* GRTresna
 * Copyright 2024 The GRTL Collaboration.
 * Please refer to LICENSE in GRTresna's root directory.
 */

#include "mpi.h"
#include <iostream>

#include "CTTKHybrid.hpp"
#include "GRParmParse.hpp"
#include "RadiationOutput.hpp"
#include "GRSolver.hpp"

using namespace std;

int main(int argc, char *argv[])
{
    int status = 0;
#ifdef _OPENMP
    std::cout << "#threads = " << omp_get_max_threads() << std::endl;
#endif
#ifdef CH_MPI
    MPI_Init(&argc, &argv);
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if (rank == 0)
        cout << "Running with MPI" << endl;
#endif

    if (argc < 2)
    {
        cerr << " usage " << argv[0] << " <input_file_name> " << endl;
        exit(0);
    }

    // Read params input file
    char *inFile = argv[1];
    GRParmParse pp(argc - 2, argv + 2, NULL, inFile);

    // The exported prescription is explicitly CTTKHybrid with expanding local K.
    GRSolver<CTTKHybrid<WallWithRadiation>, WallWithRadiation> solver(pp);
    pout() << "Using CTTK Hybrid" << endl;

    solver.setup();
    status = solver.run();

#ifdef CH_MPI
    MPI_Finalize();
#endif
    return status;
}
