#include "RgcpSolution.h"

RgcpSolution::RgcpSolution(const std::string& name, const std::vector<int>& colors, int maxColors, double penalty) : GraphColoringSolution(name, colors), k(maxColors), totalPenalty(penalty) {}

// stampa della soluzione
std::ostream& RgcpSolution::print(std::ostream& os) const {
    os << "\n----------------------------\n"
       << "Nome istanza: " << instanceName << "\n"
       << "Colori utilizzati (k): " << k << "\n"
       << "Costo totale penalita': " << totalPenalty << "\n";

    for (size_t i = 0; i < vertexColors.size(); ++i) {
        os << "Vertice " << (i + 1) << " -> Colore " << vertexColors[i] << "\n";
    }
    os << "----------------------------\n";
    return os;
}