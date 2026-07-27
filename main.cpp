#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "IcpInstance.h"
#include "IcpSolver.h"
#include "ProblemSolution.h"
#include "RgcpInstance.h"
#include "RgcpSolver.h"
#include "VcpInstance.h"
#include "VcpSolver.h"

// funzione globale per interpretare e caricare i file
ProblemInstance* CreateProblemInstance(int problem, const std::string& filename) {

    std::string percorsoCompleto = "instances/" + filename; // percorso relativo della cartella
    std::ifstream file(percorsoCompleto);
    if (!file.is_open()) {
        return nullptr;
    }

    std::string tag; // identifica le parole chiave nei file come vertexes o penalties

    // vcp
    if (problem == 1) {
        int n = 0;
        while (file >> tag) {
            if (tag == "VERTEXES") { file >> n; }   // salva il numero di VERTEXES in n
            if (tag == "ADJACENCIES") { break; }    // stop: inizia la matrice
        }

        VcpInstance* instance = new VcpInstance(filename, n);

        // i: nodo partenza, j: nodo arrivo
        // val = 1 allora c'è un arco
        for (int i = 0; i < n - 1; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int val;
                file >> val;
                if (val == 1) { instance->addEdge(i, j); }
            }
        }

        return instance;
    }

    // rgcp
    else if (problem == 2) { 
        int n = 0, k = 0;
        while (file >> tag) {
            if (tag == "VERTEXES") { file >> n; }   // salva il numero di VERTEXES in n
            if (tag == "COLORS") { file >> k; }     // salva il numero di COLORS in k
            if (tag == "ADJACENCIES") { break; }    // stop: inizia la matrice
        }

        RgcpInstance* instance = new RgcpInstance(filename, n, k);

        // i: nodo di partenza, j: nodo di arrivo
        for (int i = 0; i < n - 1; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int val;
                file >> val;
                if (val == 1) { instance->addEdge(i, j); }
            }
        }

        // nel file scorre fino al blocco penalità
        while (file >> tag) {
            if (tag == "PENALTIES") { break; }
        }

        // lettura delle pentalità dal file
        // i: nodo di partenza, j: nodo di arrivo
        for (int i = 0; i < n - 1; ++i) {
            for (int j = i + 1; j < n; ++j) {
                double penaltyValue;
                file >> penaltyValue;
                if (penaltyValue > 0.0) { instance->setPenalty(i, j, penaltyValue); }
            }
        }

        return instance;
    }

    // icp
    else if (problem == 3) {
        int n = 0, theta = 0;
        while (file >> tag) {
            if (tag == "VERTEXES") { file >> n; }   // salva il numero di VERTEXES in n
            if (tag == "ADJACENCIES") { break; }    // stop: inizia la matrice
        }

        // i: nodo di partenza, j: nodo di arrivo
        // memorizziamo temporaneamente le adiacenze perchè per creare l'obj ci serve tetha
        std::vector<std::vector<int>> temp(n, std::vector<int>(n, 0));
        for (int i = 0; i < n - 1; ++i) {
            for (int j = i + 1; j < n; ++j) {
                file >> temp[i][j];
            }
        }

        // legge e salva il valore di tetha
        while (file >> tag) {
            if (tag == "THETA") { file >> theta; break; }   
        }

        IcpInstance* instance = new IcpInstance(filename, n, theta);

        // i: nodo di partenza, j: nodo di arrivo
        // popoliamo gli archi dell istanza con i dati memorizzati in precedenza
        for (int i = 0; i < n - 1; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (temp[i][j] == 1) { instance->addEdge(i, j); }
            }
        }

        return instance;

    }

    return nullptr;
}

int main() {
    ProblemInstance* currentInstance = nullptr; // istanza corrente
    ProblemSolution* currentSolution = nullptr; // soluzione corrente
    int problemaCorrente = 0; // indicatore del problema selezionato dall utente: 1 vcp, 2 rgcp, 3 icp

    int scelta = -1;
    while (scelta != 5) {
        std::cout << "\n1. Seleziona il problema di colorazione\n"
            << "2. Importa e risolvi un'istanza da file di testo\n"
            << "3. Stampa la soluzione corrente\n"
            << "4. Esportare su file la soluzione corrente\n"
            << "5. Esci\n\n"
            << "Inserisci la tua scelta (1-5): ";
        std::cin >> scelta;

        switch (scelta) {
        case 1: {
            int sottoScelta = 0;
            std::cout << "1. VCP (Vertex Coloring Problem)\n"
                << "2. RGCP (Robust Graph Coloring Problem)\n"
                << "3. ICP (Improper Coloring Problem)\n"
                << "\nScegli il problema: ";
            std::cin >> sottoScelta;

            if (sottoScelta == 1 || sottoScelta == 2 || sottoScelta == 3) {
                problemaCorrente = sottoScelta;
                // svuota preventivamente la memoria se l utente cambia tipologia di problema
                if (currentInstance != nullptr) { delete currentInstance; currentInstance = nullptr; }
                if (currentSolution != nullptr) { delete currentSolution; currentSolution = nullptr; }
                std::cout << "Problema impostato correttamente\n";
            }
            else {
                std::cout << "Opzione non valida o non disponibile\n";
            }
            break;
        }

        case 2: {
            if (problemaCorrente == 0) {
                std::cout << "Nessun problema selezionato, esegui prima l'opzione 1\n";
                break;
            }

            // pulizia dei vecchi puntatori prima di sovrascrivere i dati con un nuovo inserimento
            if (currentInstance != nullptr) { delete currentInstance; currentInstance = nullptr; }
            if (currentSolution != nullptr) { delete currentSolution; currentSolution = nullptr; }

            std::string nomeFile;
            std::cout << "Inserisci il nome del file da importare (es. rgcp_10_5_1.col): ";
            std::cin >> nomeFile;

            currentInstance = CreateProblemInstance(problemaCorrente, nomeFile);

            if (currentInstance == nullptr) {
                std::cout << "Errore nell'apertura o nel caricamento del file\n";
                break;
            }

            std::cout << "Risoluzione in corso...\n";

            if (problemaCorrente == 1) {
                VcpSolver solutore;
                currentSolution = solutore.solve(currentInstance);
                std::cout << "Istanza VCP risolta con successo!\n";
            }
            else if (problemaCorrente == 2) {
                RgcpSolver solutore;
                currentSolution = solutore.solve(currentInstance);
                std::cout << "Istanza RGCP risolta con successo!\n";
            }
            else if (problemaCorrente == 3) {
                IcpSolver solutore;
                currentSolution = solutore.solve(currentInstance);
                std::cout << "Istanza ICP risolta con successo!\n";
            }
            break;
        }

        case 3: {
            if (currentSolution == nullptr) {
                std::cout << "Nessuna soluzione memorizzata, esegui prima l'opzione 2\n";
                break;
            }
            currentSolution->print(std::cout);
            break;
        }

        case 4: {
            if (currentSolution == nullptr) {
                std::cout << "Nessuna soluzione memorizzata, esegui prima l'opzione 2\n";
                break;
            }
            std::ofstream fileOutput("soluzione_corrente.txt");
            if (!fileOutput.is_open()) {
                std::cout << "Impossibile creare il file di esportazione\n";
                break;
            }
            currentSolution->print(fileOutput);
            fileOutput.close();
            std::cout << "Soluzione esportata in soluzione_corrente.txt\n";
            break;
        }

        case 5:
            std::cout << "Chiusura dell'applicazione\n";
            break;

        default:
            std::cout << "Scelta non valida!\n";
            break;
        }
    }

    // blocco conclusivo per il rilascio sicuro di tutta la memoria dinamica allocata prima di uscire
    if (currentInstance != nullptr) delete currentInstance;
    if (currentSolution != nullptr) delete currentSolution;
    return 0;
}