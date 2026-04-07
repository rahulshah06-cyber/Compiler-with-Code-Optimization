#ifndef TAC_H
#define TAC_H

#include "parser.h"
#include <vector>
#include <string>

// Three Address Code instruction
struct TACInstruction {
    std::string op;
    std::string arg1;
    std::string arg2;
    std::string result;
};

class TACGenerator {
public:
    TACGenerator(std::unique_ptr<ASTNode> ast, const std::string& source = "");
    std::vector<TACInstruction> generate();
    
private:
    std::unique_ptr<ASTNode> ast;
    std::vector<TACInstruction> code;
    std::string sourceCode;  // Store source for analysis
};

#endif // TAC_H
