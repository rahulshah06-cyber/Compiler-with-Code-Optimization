#include "../include/optimizer.h"
#include <set>

Optimizer::Optimizer(const std::vector<TACInstruction>& code)
    : code(code) {}

std::vector<TACInstruction> Optimizer::optimize() {
    optimized = code;
    
    deadCodeElimination();
    constantFolding();
    commonSubexpressionElimination();
    
    return optimized;
}

void Optimizer::deadCodeElimination() {
    std::vector<TACInstruction> result;
    bool inReachableCode = true;
    
    for (const auto& instr : optimized) {
        if (instr.op == "return") {
            result.push_back(instr);
            inReachableCode = false;
        } else if (instr.op == "label") {
            inReachableCode = true;
            result.push_back(instr);
        } else if (inReachableCode) {
            result.push_back(instr);
        }
    }
    
    optimized = result;
}

void Optimizer::constantFolding() {
    for (auto& instr : optimized) {
        if (instr.op == "+" || instr.op == "-" || instr.op == "*" || instr.op == "/") {
            if (instr.arg1[0] >= '0' && instr.arg1[0] <= '9' &&
                instr.arg2[0] >= '0' && instr.arg2[0] <= '9') {
                
                int val1 = std::stoi(instr.arg1);
                int val2 = std::stoi(instr.arg2);
                int result = 0;
                
                if (instr.op == "+") result = val1 + val2;
                else if (instr.op == "-") result = val1 - val2;
                else if (instr.op == "*") result = val1 * val2;
                else if (instr.op == "/" && val2 != 0) result = val1 / val2;
                
                instr.op = "=";
                instr.arg1 = std::to_string(result);
                instr.arg2 = "";
            }
        }
    }
}

void Optimizer::commonSubexpressionElimination() {
    std::set<std::string> seenExpressions;
    std::vector<TACInstruction> result;
    
    for (const auto& instr : optimized) {
        std::string expr = instr.op + "_" + instr.arg1 + "_" + instr.arg2;
        
        if ((instr.op == "+" || instr.op == "*") && seenExpressions.count(expr)) {
            continue; // Skip duplicate
        }
        
        seenExpressions.insert(expr);
        result.push_back(instr);
    }
    
    optimized = result;
}
