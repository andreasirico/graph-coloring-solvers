#pragma once
#include <string>

class ProblemInstance {
protected:
	std::string instanceName;

public:
	// definizione del costruttore
	ProblemInstance(const std::string& name);

	// definizione del distruttore virtuale
	virtual ~ProblemInstance();

	// definizione del metodo che ritorna il nome dell'istanza
	std::string getInstanceName() const;
};

