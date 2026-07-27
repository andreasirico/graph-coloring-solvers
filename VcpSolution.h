#pragma once
#include "GraphColoringSolution.h"

class VcpSolution : public GraphColoringSolution {
private:
    // numero di colori diversi usati
    int numColorsUsed;

public:
    // costruttore
    VcpSolution(const std::string& name, const std::vector<int>& colors, int totalColors);

    // distruttore
    virtual ~VcpSolution();

    // metodo della classe base astratta
    virtual std::ostream& print(std::ostream& os) const override;
};

