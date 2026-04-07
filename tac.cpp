#include "../include/tac.h"
#include <string>
#include <sstream>
#include <cctype>
#include <regex>
#include <algorithm>

TACGenerator::TACGenerator(std::unique_ptr<ASTNode> ast, const std::string& source)
    : ast(std::move(ast)), sourceCode(source) {}

// Helper functions
bool isIdentifierStart(char c) {
    return isalpha(c) || c == '_';
}

bool isIdentifierChar(char c) {
    return isalnum(c) || c == '_';
}

bool isDigit(char c) {
    return isdigit(c);
}

std::string trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

// Extract all variable declarations
std::vector<std::string> extractVariables(const std::string& source) {
    std::vector<std::string> vars;
    std::regex intPattern("int\\s+([a-zA-Z_][a-zA-Z0-9_]*)");
    std::smatch match;
    std::string::const_iterator searchStart(source.cbegin());
    
    while (std::regex_search(searchStart, source.cend(), match, intPattern)) {
        std::string var = match[1].str();
        if (std::find(vars.begin(), vars.end(), var) == vars.end() && var != "main") {
            vars.push_back(var);
        }
        searchStart = match.suffix().first;
    }
    return vars;
}

// Extract statements (lines ending with semicolon, excluding declarations and braces)
std::vector<std::string> extractStatements(const std::string& source) {
    std::vector<std::string> statements;
    
    // Try to find the main function body first
    size_t mainPos = source.find("main");
    if (mainPos == std::string::npos) {
        mainPos = source.find("void");
        if (mainPos == std::string::npos) mainPos = source.find("int");
    }
    
    // Find opening brace after main
    size_t braceStart = source.find('{', mainPos);
    if (braceStart == std::string::npos) return statements;
    
    // Find closing brace
    size_t braceEnd = source.rfind('}');
    if (braceEnd == std::string::npos || braceEnd <= braceStart) return statements;
    
    // Extract body between braces
    std::string body = source.substr(braceStart + 1, braceEnd - braceStart - 1);
    
    // Now split by semicolons
    size_t start = 0;
    while (start < body.length()) {
        size_t end = body.find(';', start);
        if (end == std::string::npos) break;
        
        std::string stmt = body.substr(start, end - start);
        stmt = trim(stmt);
        
        // Skip empty statements, includes, and sole braces
        if (!stmt.empty() && stmt != "{" && stmt != "}") {
            statements.push_back(stmt);
        }
        start = end + 1;
    }
    
    return statements;
}

// Parse an assignment statement and return TAC instructions
std::vector<TACInstruction> parseAssignment(const std::string& stmt, int& tempCount) {
    std::vector<TACInstruction> result;
    
    size_t eqPos = stmt.find('=');
    if (eqPos == std::string::npos) return result;
    
    std::string lhs = trim(stmt.substr(0, eqPos));
    std::string rhs = trim(stmt.substr(eqPos + 1));
    
    // Remove "int" prefix if present
    if (lhs.find("int ") == 0) {
        lhs = trim(lhs.substr(4));
    }
    
    // Handle multiple declarations like: a = 5, b = 3 or just a = 5
    // First, just get the immediate LHS (before any comma in the RHS)
    std::string immediateVar = lhs;
    
    // Extract the value for this specific variable
    // If RHS has commas, we need to be more careful
    std::string rhsValue = rhs;
    
    // If the RHS looks like "5, b = 3", extract just "5"
    size_t commaPos = rhs.find(',');
    if (commaPos != std::string::npos && immediateVar.find(',') == std::string::npos) {
        // Only one variable on LHS, multiple assignments on RHS
        // This is like: a = 5, b = 3
        // We only care about the first value
        rhsValue = trim(rhs.substr(0, commaPos));
    }
    
    // Check for operators in RHS (only the part we care about)
    bool hasOperator = rhsValue.find('+') != std::string::npos ||
                       rhsValue.find('-') != std::string::npos ||
                       rhsValue.find('*') != std::string::npos ||
                       rhsValue.find('/') != std::string::npos;
    
    if (hasOperator) {
        // Parse expression with operators
        std::string current = "";
        std::vector<std::string> terms;
        std::vector<char> ops;
        
        for (size_t i = 0; i < rhsValue.length(); ++i) {
            char c = rhsValue[i];
            if (c == '+' || c == '-' || c == '*' || c == '/') {
                if (!current.empty()) {
                    terms.push_back(trim(current));
                    ops.push_back(c);
                    current = "";
                }
            } else {
                current += c;
            }
        }
        if (!current.empty()) {
            terms.push_back(trim(current));
        }
        
        // Generate TAC for expression evaluation
        if (terms.size() > 0) {
            std::string accumulator = terms[0];
            
            for (size_t i = 0; i < ops.size() && i + 1 < terms.size(); ++i) {
                std::string tempVar = "t" + std::to_string(tempCount++);
                std::string opStr(1, ops[i]);
                result.push_back({opStr, accumulator, terms[i + 1], tempVar});
                accumulator = tempVar;
            }
            
            result.push_back({"=", accumulator, "", immediateVar});
        }
    } else {
        // Simple assignment
        result.push_back({"=", rhsValue, "", immediateVar});
    }
    
    return result;
}

// Parse if statement
std::vector<TACInstruction> parseIfStatement(const std::string& stmt, int& tempCount) {
    std::vector<TACInstruction> result;
    
    size_t ifPos = stmt.find("if");
    if (ifPos == std::string::npos) return result;
    
    size_t parenStart = stmt.find('(', ifPos);
    if (parenStart == std::string::npos) return result;
    
    // Find matching closing parenthesis
    int parenCount = 1;
    size_t parenEnd = parenStart + 1;
    while (parenEnd < stmt.length() && parenCount > 0) {
        if (stmt[parenEnd] == '(') parenCount++;
        else if (stmt[parenEnd] == ')') parenCount--;
        if (parenCount > 0) parenEnd++;
    }
    
    if (parenCount != 0) return result;  // Unmatched parentheses
    
    std::string condition = stmt.substr(parenStart + 1, parenEnd - parenStart - 1);
    condition = trim(condition);
    
    // Replace %% with % for processing
    size_t pos = 0;
    while ((pos = condition.find("%%", pos)) != std::string::npos) {
        condition.replace(pos, 2, "%");
        pos += 1;
    }
    
    // Look for comparison operator
    std::string compOp = "";
    size_t compPos = std::string::npos;
    
    if (condition.find("==") != std::string::npos) {
        compOp = "==";
        compPos = condition.find("==");
    } else if (condition.find("!=") != std::string::npos) {
        compOp = "!=";
        compPos = condition.find("!=");
    } else if (condition.find("<=") != std::string::npos) {
        compOp = "<=";
        compPos = condition.find("<=");
    } else if (condition.find(">=") != std::string::npos) {
        compOp = ">=";
        compPos = condition.find(">=");
    } else if (condition.find("<") != std::string::npos && condition.find("<=") == std::string::npos) {
        compOp = "<";
        compPos = condition.find("<");
    } else if (condition.find(">") != std::string::npos && condition.find(">=") == std::string::npos) {
        compOp = ">";
        compPos = condition.find(">");
    }
    
    if (!compOp.empty() && compPos != std::string::npos) {
        std::string lhs = trim(condition.substr(0, compPos));
        std::string rhs = trim(condition.substr(compPos + compOp.length()));
        
        // Check if LHS has operators (like n % 2)
        size_t modPos = lhs.find('%');
        if (modPos != std::string::npos) {
            std::string lhsLeft = trim(lhs.substr(0, modPos));
            std::string lhsRight = trim(lhs.substr(modPos + 1));
            std::string tempVar1 = "t" + std::to_string(tempCount++);
            result.push_back({"%", lhsLeft, lhsRight, tempVar1});
            
            std::string tempVar2 = "t" + std::to_string(tempCount++);
            result.push_back({compOp, tempVar1, rhs, tempVar2});
            result.push_back({"if", tempVar2, "", ""});
        } else {
            std::string tempVar = "t" + std::to_string(tempCount++);
            result.push_back({compOp, lhs, rhs, tempVar});
            result.push_back({"if", tempVar, "", ""});
        }
    }
    
    return result;
}

// Extract printf calls
std::vector<std::pair<std::string, std::string>> extractPrintfCalls(const std::string& source) {
    std::vector<std::pair<std::string, std::string>> calls;
    // Look for printf("...") or printf("...", args)
    std::regex printfPattern("printf\\s*\\(\\s*\"([^\"]*)\"\\s*(?:,\\s*([^)]*))?\\s*\\)");
    std::smatch match;
    std::string::const_iterator searchStart(source.cbegin());
    
    while (std::regex_search(searchStart, source.cend(), match, printfPattern)) {
        std::string format = match[1].str();
        std::string args = match.size() > 2 && !match[2].str().empty() ? match[2].str() : "";
        // Avoid duplicates
        bool isDuplicate = false;
        for (const auto& call : calls) {
            if (call.first == format && call.second == args) {
                isDuplicate = true;
                break;
            }
        }
        if (!isDuplicate) {
            calls.push_back({format, args});
        }
        searchStart = match.suffix().first;
    }
    return calls;
}

std::vector<TACInstruction> TACGenerator::generate() {
    std::vector<TACInstruction> instructions;
    
    if (sourceCode.empty()) {
        instructions.push_back({"label", "main", "", ""});
        instructions.push_back({"return", "0", "", ""});
        return instructions;
    }
    
    // Normalize the source code - replace %% with %
    std::string normalizedSource = sourceCode;
    size_t pos = 0;
    while ((pos = normalizedSource.find("%%", pos)) != std::string::npos) {
        normalizedSource.replace(pos, 2, "%");
        pos += 1;
    }
    
    instructions.push_back({"label", "main", "", ""});
    
    // Extract all variables and declare them
    auto vars = extractVariables(normalizedSource);
    for (const auto& var : vars) {
        instructions.push_back({"var", var, "", "int"});
    }
    
    // Extract statements
    auto statements = extractStatements(normalizedSource);
    int tempCount = 0;
    
    // Process each statement
    for (const auto& stmt : statements) {
        // Check if it's an assignment
        if (stmt.find('=') != std::string::npos && stmt.find("==") == std::string::npos) {
            auto assignInstr = parseAssignment(stmt, tempCount);
            instructions.insert(instructions.end(), assignInstr.begin(), assignInstr.end());
        }
        // Check if it's an if statement
        else if (stmt.find("if") != std::string::npos) {
            auto ifInstr = parseIfStatement(stmt, tempCount);
            instructions.insert(instructions.end(), ifInstr.begin(), ifInstr.end());
        }
        // Check if it's a printf/print statement
        else if (stmt.find("printf") != std::string::npos) {
            auto printfCalls = extractPrintfCalls(stmt);
            for (const auto& call : printfCalls) {
                instructions.push_back({"print", "\"" + call.first + "\"", call.second, ""});
            }
        }
        // Check if it's a return statement
        else if (stmt.find("return") != std::string::npos) {
            size_t returnPos = stmt.find("return");
            std::string retValue = trim(stmt.substr(returnPos + 6));
            instructions.push_back({"return", retValue, "", ""});
        }
    }
    
    // Make sure we have a return statement
    bool hasReturn = false;
    for (const auto& instr : instructions) {
        if (instr.op == "return") {
            hasReturn = true;
            break;
        }
    }
    if (!hasReturn) {
        instructions.push_back({"return", "0", "", ""});
    }
    
    return instructions;
}
