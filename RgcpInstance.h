#include "GraphColoringInstance.h"

class RgcpInstance : public GraphColoringInstance {
private:
    int k; // numero massimo di colori consentiti
    std::vector<std::vector<double>> penalties; // matriceper i costi associati ai nodi non adiacenti dello stesso colore

public:
    // costruttore
    RgcpInstance(const std::string& name, int vertices, int allowedColors);

    // distruttore
    virtual ~RgcpInstance();

    // restituisce il numero di colori max
    int getK() const; 

    // inserisce il costo di penalità tra due nodi nella matrice
    void setPenalty(int u, int v, double cost); 

    // legge il costo di penalità tra due nodi dalla matrice
    double getPenalty(int u, int v) const; 
};
