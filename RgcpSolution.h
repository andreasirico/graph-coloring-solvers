#pragma once
#include "GraphColoringSolution.h" 

class RgcpSolution : public GraphColoringSolution {
private:
    int k;                  // num max di colori consentiti
    double totalPenalty;    // valore della funzione obiettivo ovvero la somma delle penalita accumulate

public:
    // costruttore
    RgcpSolution(const std::string& name, const std::vector<int>& colors, int maxColors, double penalty);
    
    // distruttore
    virtual ~RgcpSolution() {}

    // stampa della soluzione
    virtual std::ostream& print(std::ostream& os) const override;
};