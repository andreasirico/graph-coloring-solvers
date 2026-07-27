#include "IcpSolver.h"
#include "IcpInstance.h"
#include "IcpSolution.h"
#include <vector>

// costruttore
IcpSolver::IcpSolver() {}

// distruttore
IcpSolver::~IcpSolver() {}

// definizione dell'algoritmo di risoluzione icp
ProblemSolution* IcpSolver::solve(const ProblemInstance* instance) {

    // assicuriamo che l'obj ricevuto sia effettivamente un istanza di icp
    // se l'utente commette un errore nel main il cast fallisce e ritorna nullptr
    const IcpInstance* icpInstance = dynamic_cast<const IcpInstance*>(instance);
    if (!icpInstance) {
        return nullptr;
    }

    // memoriziamo il numero di nodi
    int n = icpInstance->getNumVertices();

    // inizializziamo il vettore dei colori (0 : non ancora colorato)
    std::vector<int> colors(n, 0);

    // memorizziamo il valore di theta
    int theta = icpInstance->getTheta();

    // tiene traccia del numero massimo di colori utilizzati
    int currentK = 0;

    // assegnamo un colore a ciascun nodo u
    for (int u = 0; u < n; ++u) {
        int chosenColor = -1;

        // proviamo ad assegnare uno dei colori gia esistenti
        for (int c = 1; c <= currentK; ++c) {
            // conta quanti vicini di u hanno gia il colore c
            int uNeighborsWithC = 0;
            for (int v = 0; v < n; ++v) {
                if (v != u && icpInstance->areAdjacent(u, v) && colors[v] == c) {
                    uNeighborsWithC++;
                }
            }

            // se u ha meno di theta vicini con il colore c verifichiamo i vicini
            if (uNeighborsWithC < theta) {
                bool violatesNeighborLimit = false;

                // verifichiamo che nessun vicino colorato con c superi la soglia theta
                for (int v = 0; v < n; ++v) {
                    if (v != u && icpInstance->areAdjacent(u, v) && colors[v] == c) {
                        // conta quanti vicini di v hanno gia il colore c
                        int vNeighborsWithC = 0;
                        for (int w = 0; w < n; ++w) {
                            if (w != v && icpInstance->areAdjacent(v, w) && colors[w] == c) {
                                vNeighborsWithC++;
                            }
                        }

                        // se il vicino v ha gia raggiunto la soglia non possiamo usare questo colore
                        if (vNeighborsWithC >= theta) {
                            violatesNeighborLimit = true;
                            break;
                        }
                    }
                }

                // se non ci sono violazioni il colore c e valido
                if (!violatesNeighborLimit) {
                    chosenColor = c;
                    break;
                }
            }
        }

        // se nessun colore esistente e compatibile incrementiamo k e creiamo un colore nuovo
        if (chosenColor == -1) {
            currentK++;
            chosenColor = currentK;
        }

        colors[u] = chosenColor; // assegna il colore migliore trovato al nodo u
    }

    // soluzione
    return new IcpSolution(icpInstance->getInstanceName(), colors, currentK, theta);
}