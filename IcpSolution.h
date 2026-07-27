#pragma once
#include "GraphColoringSolution.h"

class IcpSolution : public GraphColoringSolution {
private:
    int k;           // numero min di colori trovato dal solutore
    int theta;

public:
    // costruttore
    IcpSolution(const std::string& name, const std::vector<int>& colors, int colorsUsed, int thetaValue);

    // distruttore
    virtual ~IcpSolution() {}

    // stampa della soluzione
    std::ostream& print(std::ostream& os) const override;
};

