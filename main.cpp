#include "../include/lexer.h"
#include "../include/parser.h"
#include "../include/tac.h"
#include "../include/optimizer.h"
#include "../include/codegen.h"

#include <iostream>
#include <fstream>
#include <sstream>

int main() {
    try {
        std::cout << "=== Compiler Project ===" << std::endl;
        std::cout << "Starting compilation..." << std::endl << std::endl;
        
        // Read input file
        std::ifstream inputFile("input/input.txt");
        if (!inputFile) {
            std::cerr << "Error: Cannot open input file" << std::endl;
            return 1;
        }
        
        std::stringstream buffer;
        buffer << inputFile.rdbuf();
        std::string source = buffer.str();
        inputFile.close();
        
        std::cout << "Input source code:" << std::endl;
        std::cout << "---" << std::endl;
        std::cout << source << std::endl;
        std::cout << "---" << std::endl << std::endl;
        
        // Phase 1: Lexical Analysis
        std::cout << "[Phase 1] Lexical Analysis..." << std::endl;
        Lexer lexer(source);
        auto tokens = lexer.tokenize();
        
        std::ofstream tokensFile("output/tokens.txt");
        tokensFile << "=== TOKENS ===" << std::endl;
        tokensFile << "Total tokens: " << tokens.size() << std::endl << std::endl;
        for (const auto& token : tokens) {
            tokensFile << "Type: " << token.type << " | Value: " << token.value 
                      << " | Line: " << token.line << " | Col: " << token.column << std::endl;
        }
        tokensFile.close();
        std::cout << "  Generated " << tokens.size() << " tokens" << std::endl;
        
        // Phase 2: Parsing
        std::cout << "[Phase 2] Syntax Analysis (Parsing)..." << std::endl;
        Parser parser(tokens);
        auto ast = parser.parse();
        std::cout << "  AST generated" << std::endl;
        
        // Phase 3: TAC Generation
        std::cout << "[Phase 3] Three-Address Code (TAC) Generation..." << std::endl;
        TACGenerator tacGen(std::move(ast), source);  // Pass source code to TAC
        auto tacCode = tacGen.generate();
        
        std::ofstream tacFile("output/tac.txt");
        tacFile << "=== THREE-ADDRESS CODE ===" << std::endl;
        tacFile << "Total instructions: " << tacCode.size() << std::endl << std::endl;
        for (size_t i = 0; i < tacCode.size(); ++i) {
            const auto& instr = tacCode[i];
            tacFile << "[" << i << "] " << instr.op << " | arg1: " << instr.arg1 
                   << " | arg2: " << instr.arg2 << " | result: " << instr.result << std::endl;
        }
        tacFile.close();
        std::cout << "  Generated " << tacCode.size() << " TAC instructions" << std::endl;
        
        // Phase 4: Optimization
        std::cout << "[Phase 4] Code Optimization..." << std::endl;
        Optimizer optimizer(tacCode);
        auto optimizedCode = optimizer.optimize();
        
        std::ofstream optimizedFile("output/optimized.txt");
        optimizedFile << "=== OPTIMIZED CODE ===" << std::endl;
        optimizedFile << "Total instructions after optimization: " << optimizedCode.size() << std::endl << std::endl;
        for (size_t i = 0; i < optimizedCode.size(); ++i) {
            const auto& instr = optimizedCode[i];
            optimizedFile << "[" << i << "] " << instr.op << " | arg1: " << instr.arg1 
                         << " | arg2: " << instr.arg2 << " | result: " << instr.result << std::endl;
        }
        optimizedFile.close();
        std::cout << "  Optimized to " << optimizedCode.size() << " instructions" << std::endl;
        
        // Phase 5: Code Generation
        std::cout << "[Phase 5] Code Generation (x86-64 Assembly)..." << std::endl;
        CodeGenerator codegen(optimizedCode);
        auto targetCode = codegen.generate();
        
        std::ofstream targetFile("output/target_code.txt");
        targetFile << targetCode;
        targetFile.close();
        std::cout << "  Generated assembly code" << std::endl;
        
        std::cout << std::endl << "=== Compilation completed successfully! ===" << std::endl;
        std::cout << "Output files generated:" << std::endl;
        std::cout << "  - output/tokens.txt" << std::endl;
        std::cout << "  - output/tac.txt" << std::endl;
        std::cout << "  - output/optimized.txt" << std::endl;
        std::cout << "  - output/target_code.txt" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
