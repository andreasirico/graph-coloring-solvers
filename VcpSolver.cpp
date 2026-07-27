#include "VcpSolver.h"
#include "VcpInstance.h"
#include "VcpSolution.h"
#include <vector>

// costruttore
VcpSolver::VcpSolver() {}

// distruttore
VcpSolver::~VcpSolver() {}

// implementazione dell'algoritmo di risoluzione vcp
ProblemSolution* VcpSolver::solve(const ProblemInstance* instance) {

    // assicuriamo che l'obj ricevuto sia effettivamente un istanza del vcp
    // se l'utente commette un errore nel main il cast fallisce e ritorna nullptr
    const VcpInstance* vcpInstance = dynamic_cast<const VcpInstance*>(instance);
    if (!vcpInstance) {
        return nullptr;
    }

    // memoriziamo il numero di nodi
    int n = vcpInstance->getNumVertices();

    // inizializziamo il vettore dei colori (0 : non ancora colorato)
    std::vector<int> colors(n, 0);
    int maxColorUsed = 0;

    // il primo nodo (nodo 0) prende il colore 1
    colors[0] = 1;
    maxColorUsed = 1;

    // vettore temporaneo che contenere i colori vietati per il nodo che stiamo verificando
    std::vector<bool> colorForbidden(n + 1, false);

    // Ciclo sui nodi rimasti (dal secondo nodo fino all'ultimo)
    for (int u = 1; u < n; ++u) {

        // inizializzazione dei colori vietati
        for (size_t i = 0; i < colorForbidden.size(); ++i)
            colorForbidden[i] = false;

        // Controlla i vicini adiacenti
        for (int v = 0; v < n; ++v) {
            // controllo se u e v sono collegati e se v ha già ricevuto un colore
            if (vcpInstance->areAdjacent(u, v) && colors[v] != 0) {
                // in tal caso il colore di v è vietato per u
                colorForbidden[colors[v]] = true;
            }
        }

        // troviamo un colore valido, partendo dal colore 1
        int Color = 1;
        while (colorForbidden[Color]) {
            Color++;
        }

        // assegna il colore trovato
        colors[u] = Color;

        if (Color > maxColorUsed) {
            maxColorUsed = Color;
        }
    }

    // soluzione
    return new VcpSolution(vcpInstance->getInstanceName(), colors, maxColorUsed);
}
