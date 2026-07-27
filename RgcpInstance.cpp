#include "RgcpInstance.h"

RgcpInstance::RgcpInstance(const std::string& name, int vertices, int maxColors) : GraphColoringInstance(name, vertices), k(maxColors) {
    // dimensiona la matrice in base al numero di nodi e azzera tutti i costi iniziali
    penalties.resize(vertices, std::vector<double>(vertices, 0.0));
}

// distruttor
RgcpInstance::~RgcpInstance() {}

// restituisce il valore intero di k
int RgcpInstance::getK() const {
    return k;
}

// imposta la penalita
void RgcpInstance::setPenalty(int u, int v, double cost) {
    if (u >= 0 && u < getNumVertices() && v >= 0 && v < getNumVertices()) {
        penalties[u][v] = cost;
        penalties[v][u] = cost;
    }
}

// restituisce la penalita memorizzata oppure zero se gli indici sono fuori dai limiti
double RgcpInstance::getPenalty(int u, int v) const {
    if (u >= 0 && u < getNumVertices() && v >= 0 && v < getNumVertices()) {
        return penalties[u][v];
    }
    return 0.0;
}