#include "IcpInstance.h"

// costruttore
IcpInstance::IcpInstance(const std::string& name, int vertices, int thetaValue) : GraphColoringInstance(name, vertices), theta(thetaValue) {}

// distruttore
IcpInstance::~IcpInstance() {}

// restituisce il valore di theta 
int IcpInstance::getTheta() const { return theta; }