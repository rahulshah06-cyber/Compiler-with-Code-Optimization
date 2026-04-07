#ifndef CODEGEN_H
#define CODEGEN_H

#include "optimizer.h"
#include <vector>
#include <string>

class CodeGenerator {
public:
    CodeGenerator(const std::vector<TACInstruction>& code);
    std::string generate();
    
private:
    std::vector<TACInstruction> code;
    std::string targetCode;
    
    std::string instructionToAssembly(const TACInstruction& instr);
};

#endif // CODEGEN_H
