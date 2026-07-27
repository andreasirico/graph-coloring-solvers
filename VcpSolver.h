#pragma once
#include "ProblemSolver.h"

class VcpSolver : public ProblemSolver {
public:
    // costruttore
    VcpSolver();

    // distruttore
    virtual ~VcpSolver();

    // definizione dell'algoritmo di risoluzione vcp
    virtual ProblemSolution* solve(const ProblemInstance* instance) override;
};

