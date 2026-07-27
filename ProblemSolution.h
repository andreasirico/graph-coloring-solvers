#pragma once
#include <iostream>

class ProblemSolution
{
public:
	// costruttore
	ProblemSolution();

	// distruttore
	virtual ~ProblemSolution();

	// funzione virtuale pura per la stampa della soluzione
	virtual std::ostream& print(std::ostream& os) const = 0;
};
