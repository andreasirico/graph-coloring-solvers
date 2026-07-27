#pragma once
#include "GraphColoringInstance.h"

class IcpInstance : public GraphColoringInstance {
private:
    int theta; // soglia massima di vicini dello stesso colore consentita per ciascun nodo

public:
    // costruttore
    IcpInstance(const std::string& name, int vertices, int thetaValue);

    // distruttore
    virtual ~IcpInstance();

    // restituisce il valore di theta
    int getTheta() const; 

};

