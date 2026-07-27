#pragma once
#include "ProblemSolver.h"

class RgcpSolver : public ProblemSolver {
public:
    // costruttore
    RgcpSolver();

    // distruttore
    virtual ~RgcpSolver();

    // definizione dell'algoritmo di risoluzione vcp
    virtual ProblemSolution* solve(const ProblemInstance* instance) override;
};

