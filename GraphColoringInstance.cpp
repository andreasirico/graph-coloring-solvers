#include "GraphColoringInstance.h"

// costruttore
// passa il nome alla classe madre, inizializza il numero di vertici e riempie la matrice di false
GraphColoringInstance::GraphColoringInstance(const std::string& name, int vertices) : ProblemInstance(name), numVertices(vertices), adjacencyMatrix(vertices, std::vector<bool>(vertices, false)) {}

// distruttore
GraphColoringInstance::~GraphColoringInstance() {}

// ritorna il numero di vertici
int GraphColoringInstance::getNumVertices() const {
    return numVertices;
}

// aggiunge un arco non orientato tra il nodo u e il nodo v
void GraphColoringInstance::addEdge(int u, int v) {
    // imposto i limiti
    if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
        adjacencyMatrix[u][v] = true;
        adjacencyMatrix[v][u] = true;
    }
}

// controlla se due nodi sono adiacenti (collegati da un arco)
bool GraphColoringInstance::areAdjacent(int u, int v) const {
    // imposto il range
    if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
        return adjacencyMatrix[u][v];
    }
    return false; // nodi non adiacenti
}