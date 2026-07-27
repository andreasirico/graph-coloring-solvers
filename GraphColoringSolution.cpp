#include "GraphColoringSolution.h"

// costruttore: richiede il nome dell'istanza e il vettore dei colori
GraphColoringSolution::GraphColoringSolution(const std::string& name, const std::vector<int>& colors) : ProblemSolution(), instanceName(name), vertexColors(colors) {}

// distruttore virtuale
GraphColoringSolution::~GraphColoringSolution() {}

// ritorna il vettore dei colori
const std::vector<int>& GraphColoringSolution::getVertexColors() const {
    return vertexColors;
}

