# Graph Coloring Solvers (C++)

Un'applicazione C++ orientata agli oggetti per la risoluzione di problemi di colorazione dei grafi (**Graph Coloring Problems**) tramite algoritmi euristici/greedy.

## Funzionalità principali
- **Interfaccia CLI (Command Line Interface)** per la selezione del problema e l'importazione dei file di istanza.
- Supporto per tre varianti del problema di colorazione:
  1. **Vertex Coloring Problem (VCP)**: Assegnazione dei colori ai vertici minimizzando il numero totale di colori senza conflitti adiacenti.
  2. **Robust Graph Coloring Problem (RGCP)**: Colorazione con un numero fisso di colori $k$, minimizzando le penalità derivanti da vertici non adiacenti con lo stesso colore.
  3. **Improper Coloring Problem (ICP)**: Colorazione che consente un numero massimo di conflitti locali ($\theta$) per ogni vertice.
- Export e stampa della soluzione calcolata su file di testo.

## Architettura del Codice (OOP)
Il progetto è strutturato su 3 gerarchie principali di classi basate su concetti di **ereditarietà** e **polimorfismo**:
- **Instances (`ProblemInstance`)**: Gestione dei dati di input e delle matrici di adiacenza/penalità.
- **Solvers (`ProblemSolver`)**: Implementazione dell'algoritmo euristico specifico per ogni variante.
- **Solutions (`ProblemSolution`)**: Formattazione e gestione dell'output della soluzione.

