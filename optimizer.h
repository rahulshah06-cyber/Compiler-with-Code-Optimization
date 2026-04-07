#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "tac.h"
#include <vector>

class Optimizer {
public:
    Optimizer(const std::vector<TACInstruction>& code);
    std::vector<TACInstruction> optimize();
    
private:
    std::vector<TACInstruction> code;
    std::vector<TACInstruction> optimized;
    
    void deadCodeElimination();
    void constantFolding();
    void commonSubexpressionElimination();
};

#endif // OPTIMIZER_H
