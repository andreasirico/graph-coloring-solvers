#pragma once
#include "ProblemInstance.h"
#include <vector>

class GraphColoringInstance : public ProblemInstance {
protected:
    // numero totale di nodi del grafo
    int numVertices;

    // se adjacencyMatrix[u][v] è true, esiste un arco tra il nodo u e il nodo v
    std::vector<std::vector<bool>> adjacencyMatrix;

public:
    // costruttore
    GraphColoringInstance(const std::string& name, int vertices);

    // distruttore virtuale
    virtual ~GraphColoringInstance();

    // ritorna il numero di vertici
    int getNumVertices() const;

    // aggiunge un arco non orientato tra il nodo u e il nodo v
    void addEdge(int u, int v);

    // controlla se due nodi sono adiacenti (collegati da un arco)
    bool areAdjacent(int u, int v) const;
};

