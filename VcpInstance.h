#pragma once
#include "GraphColoringInstance.h"

class VcpInstance : public GraphColoringInstance {
public:
    // costruttore
    VcpInstance(const std::string& name, int vertices);

    // distruttore
    virtual ~VcpInstance();
};

