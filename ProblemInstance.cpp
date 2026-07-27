#include "ProblemInstance.h"

// implementazione del costruttore
ProblemInstance::ProblemInstance(const std::string& name) : instanceName(name) {}

// implementazione del distruttore virtuale
ProblemInstance::~ProblemInstance() {}

// ritorna il nome dell'istanza
std::string ProblemInstance::getInstanceName() const {
	return instanceName;
}