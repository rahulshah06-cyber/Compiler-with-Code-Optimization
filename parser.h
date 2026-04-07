#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include <memory>

// Abstract Syntax Tree node
struct ASTNode {
    std::string type;
    std::string value;
};

class Parser {
public:
    Parser(const std::vector<Token>& tokens);
    std::unique_ptr<ASTNode> parse();
    
private:
    std::vector<Token> tokens;
    int position;
};

#endif // PARSER_H
