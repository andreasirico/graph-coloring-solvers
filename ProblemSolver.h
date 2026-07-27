#pragma once

// forward declaration
class ProblemInstance;
class ProblemSolution;

class ProblemSolver
{
public:
    // costruttore
    ProblemSolver();

    // distruttore
    virtual ~ProblemSolver();

    // funzione virtuale pura per risolvere il problema
    virtual ProblemSolution* solve(const ProblemInstance* instance) = 0;
};

