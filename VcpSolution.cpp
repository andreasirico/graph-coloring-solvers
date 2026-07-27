#include "VcpSolution.h"

// costruttore
VcpSolution::VcpSolution(const std::string& name, const std::vector<int>& colors, int totalColors) : GraphColoringSolution(name, colors), numColorsUsed(totalColors) {}

// distruttore
VcpSolution::~VcpSolution() {}

// stampa della soluzione
std::ostream& VcpSolution::print(std::ostream& os) const {
    os << "\n----------------------------\n"
       << "Nome istanza: " << instanceName << "\n"
       << "Colori utilizzati: " << numColorsUsed << "\n";

    for (size_t i = 0; i < vertexColors.size(); ++i) {
        os << "Vertice " << (i + 1) << " -> Colore " << vertexColors[i] << "\n";
    }
    os << "----------------------------\n";
    return os;
}