#include "../include/codegen.h"
#include <sstream>

CodeGenerator::CodeGenerator(const std::vector<TACInstruction>& code)
    : code(code) {}

std::string CodeGenerator::generate() {
    targetCode = "; Generated Assembly Code\n";
    targetCode += "; ========================\n\n";
    
    targetCode += "section .data\n";
    targetCode += "    msg db 'Output: ', 0\n\n";
    
    targetCode += "section .text\n";
    targetCode += "    global _start\n";
    targetCode += "    extern printf\n\n";
    
    for (const auto& instr : code) {
        targetCode += instructionToAssembly(instr) + "\n";
    }
    
    targetCode += "\n; End of program\n";
    targetCode += "    mov eax, 60        ; syscall exit\n";
    targetCode += "    xor edi, edi       ; exit code 0\n";
    targetCode += "    syscall\n";
    
    return targetCode;
}

std::string CodeGenerator::instructionToAssembly(const TACInstruction& instr) {
    std::string result = "; ";
    
    if (instr.op == "var") {
        result += "declare " + instr.arg1 + " as " + instr.arg2 + "\n";
        result += "    sub esp, 4          ; allocate space for " + instr.result;
    } else if (instr.op == "=") {
        result += "assign " + instr.arg1 + " to " + instr.result + "\n";
        result += "    mov eax, " + instr.arg1 + "\n";
        result += "    mov [" + instr.result + "], eax";
    } else if (instr.op == "+") {
        result += "add " + instr.arg1 + " + " + instr.arg2 + " -> " + instr.result + "\n";
        result += "    mov eax, [" + instr.arg1 + "]\n";
        result += "    add eax, [" + instr.arg2 + "]\n";
        result += "    mov [" + instr.result + "], eax";
    } else if (instr.op == "-") {
        result += "subtract " + instr.arg2 + " from " + instr.arg1 + " -> " + instr.result + "\n";
        result += "    mov eax, [" + instr.arg1 + "]\n";
        result += "    sub eax, [" + instr.arg2 + "]\n";
        result += "    mov [" + instr.result + "], eax";
    } else if (instr.op == "*") {
        result += "multiply " + instr.arg1 + " * " + instr.arg2 + " -> " + instr.result + "\n";
        result += "    mov eax, [" + instr.arg1 + "]\n";
        result += "    imul eax, [" + instr.arg2 + "]\n";
        result += "    mov [" + instr.result + "], eax";
    } else if (instr.op == "/") {
        result += "divide " + instr.arg1 + " / " + instr.arg2 + " -> " + instr.result + "\n";
        result += "    mov eax, [" + instr.arg1 + "]\n";
        result += "    mov ecx, [" + instr.arg2 + "]\n";
        result += "    cdq\n";
        result += "    idiv ecx\n";
        result += "    mov [" + instr.result + "], eax";
    } else if (instr.op == "print") {
        result += "print " + instr.arg1 + "\n";
        result += "    mov edi, msg\n";
        result += "    mov eax, [" + instr.arg1 + "]\n";
        result += "    mov esi, eax        ; second argument\n";
        result += "    xor eax, eax        ; clear eax\n";
        result += "    call printf";
    } else if (instr.op == "return") {
        result += "return " + instr.arg1 + "\n";
        result += "    mov eax, " + instr.arg1;
    } else if (instr.op == "label") {
        result = instr.arg1 + ":";
    } else if (instr.op == "if") {
        result += "conditional jump to " + instr.result + " if " + instr.arg1 + "\n";
        result += "    cmp eax, 0\n";
        result += "    je " + instr.result;
    } else {
        result += instr.op + " " + instr.arg1 + " " + instr.arg2 + " " + instr.result;
    }
    
    return result;
}
