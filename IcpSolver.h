#pragma once
#include "ProblemSolver.h"

class IcpSolver : public ProblemSolver {
public:
    // costruttore
    IcpSolver();

    // distruttore
    virtual ~IcpSolver();

    // definizione dell'algoritmo di risoluzione icp
    virtual ProblemSolution* solve(const ProblemInstance* instance) override;
};
