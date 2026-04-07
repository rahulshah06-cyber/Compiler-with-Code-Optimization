#include "../include/parser.h"
#include <iostream>

Parser::Parser(const std::vector<Token>& tokens)
    : tokens(tokens), position(0) {}

bool match(const Token& token, const std::string& type) {
    return token.type == type;
}

std::unique_ptr<ASTNode> Parser::parse() {
    auto root = std::make_unique<ASTNode>();
    root->type = "program";
    root->value = "";
    
    // Parse multiple function declarations
    while (position < tokens.size()) {
        if (match(tokens[position], "void") || match(tokens[position], "int")) {
            position++; // skip type
            if (position < tokens.size() && match(tokens[position], "IDENTIFIER")) {
                std::string funcName = tokens[position].value;
                position++;
                
                // Skip (
                if (position < tokens.size() && match(tokens[position], "LPAREN")) {
                    position++;
                }
                // Skip )
                if (position < tokens.size() && match(tokens[position], "RPAREN")) {
                    position++;
                }
                // Skip {
                if (position < tokens.size() && match(tokens[position], "LBRACE")) {
                    position++;
                }
                
                // Parse statements until }
                while (position < tokens.size() && !match(tokens[position], "RBRACE")) {
                    // Skip each statement ending with ;
                    while (position < tokens.size() && !match(tokens[position], "SEMICOLON")) {
                        position++;
                    }
                    if (position < tokens.size() && match(tokens[position], "SEMICOLON")) {
                        position++;
                    }
                }
                
                // Skip }
                if (position < tokens.size() && match(tokens[position], "RBRACE")) {
                    position++;
                }
            }
        } else {
            position++;
        }
    }
    
    return root;
}
