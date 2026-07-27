#pragma once
#include "ProblemSolution.h"
#include <vector>
#include <string>

class GraphColoringSolution : public ProblemSolution {
protected:
    // nome dell'istanza a cui la soluzione si riferisce
    std::string instanceName;

    // indice: rappresenta il nodo (da 0 a n-1)
    // valore memorizzato: rappresenta il colore assegnato a quel nodo
    std::vector<int> vertexColors;

public:
    // costruttore: richiede il nome dell'istanza e il vettore dei colori
    GraphColoringSolution(const std::string& name, const std::vector<int>& colors);

    // distruttore virtuale
    virtual ~GraphColoringSolution();

    // ritorna il vettore dei colori
    const std::vector<int>& getVertexColors() const;
};

