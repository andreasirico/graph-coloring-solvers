#include "IcpSolution.h"

// costruttore 
IcpSolution::IcpSolution(const std::string& name, const std::vector<int>& colors, int colorsUsed, int thetaValue) : GraphColoringSolution(name, colors), k(colorsUsed), theta(thetaValue) {}

// stampa della soluzione
std::ostream& IcpSolution::print(std::ostream& os) const {
    os << "\n----------------------------\n"
       << "Nome istanza: " << instanceName << "\n"
       << "Soglia max di conflitti per nodo (Theta): " << theta << "\n"
       << "Numero minimo di colori (k): " << k << "\n";

    for (size_t i = 0; i < vertexColors.size(); ++i) {
        os << "Vertice " << (i + 1) << " -> Colore " << vertexColors[i] << "\n";
    }
    os << "----------------------------\n";
    return os;
}