#include "RgcpSolver.h"
#include "RgcpInstance.h"
#include "RgcpSolution.h"
#include <vector>

// costruttore
RgcpSolver::RgcpSolver() {}

// distruttore
RgcpSolver::~RgcpSolver() {}

// definizione dell'algoritmo di risoluzione vcp
ProblemSolution* RgcpSolver::solve(const ProblemInstance* instance) {

    // assicuriamo che l'obj ricevuto sia effettivamente un istanza di rgcp
    // se l'utente commette un errore nel main il cast fallisce e ritorna nullptr
    const RgcpInstance* rgcpInstance = dynamic_cast<const RgcpInstance*>(instance);
    if (!rgcpInstance) {
        return nullptr;
    }

    // memoriziamo il numero di nodi
    int n = rgcpInstance->getNumVertices();

    // inizializziamo il vettore dei colori (0 : non ancora colorato)
    std::vector<int> colors(n, 0);

    // numero totale di colori a disposizione
    int k = rgcpInstance->getK(); 
    
    // assegnamo un colore a ciascun nodo u
    for (int u = 0; u < n; ++u) {
        // tiene traccia del punteggio di penalita per ogni singolo colore
        std::vector<double> colorPenalty(k + 1, 0.0); 

        for (int c = 1; c <= k; ++c) {
            for (int v = 0; v < n; ++v) {
                // valuta solo i nodi v che hanno gia ricevuto il colore c sotto analisi
                if (colors[v] == c) {
                    if (rgcpInstance->areAdjacent(u, v)) {
                        // se u e v sono adiacenti non possono avere lo stesso colore aggiunge un costo enorme
                        colorPenalty[c] += 1000000.0;
                    }
                    else {
                        // se u e v non sono adiacenti incrementa il punteggio con la penalita specifica
                        colorPenalty[c] += rgcpInstance->getPenalty(u, v);
                    }
                }
            }
        }

        // ricerca del colore ottimale che minimizza il punteggio di penalita calcolato
        int bestColor = 1;
        double minScore = colorPenalty[1];

        for (int c = 2; c <= k; ++c) {
            if (colorPenalty[c] < minScore) {
                minScore = colorPenalty[c];
                bestColor = c;
            }
        }
        colors[u] = bestColor; // assegna il colore migliore trovato al nodo u
    }

    // penalità complessiva
    double totalPenalty = 0.0;
    for (int u = 0; u < n; ++u) {
        for (int v = u + 1; v < n; ++v) {
            // se due nodi non sono adiacenti ma condividono lo stesso colore si accumula la penalita
            if (!rgcpInstance->areAdjacent(u, v) && colors[u] == colors[v]) {
                totalPenalty += rgcpInstance->getPenalty(u, v);
            }
        }
    }

    // soluzione
    return new RgcpSolution(rgcpInstance->getInstanceName(), colors, k, totalPenalty);
}