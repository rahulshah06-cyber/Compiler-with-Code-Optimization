#include "../include/lexer.h"
#include <cctype>
#include <sstream>

Lexer::Lexer(const std::string& source)
    : source(source), position(0), line(1), column(1) {}

bool isKeyword(const std::string& word) {
    static const std::string keywords[] = {"int", "void", "if", "else", "while", "return", "print"};
    for (const auto& kw : keywords) {
        if (word == kw) return true;
    }
    return false;
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    
    while (position < source.length()) {
        // Skip whitespace
        if (std::isspace(source[position])) {
            if (source[position] == '\n') {
                line++;
                column = 1;
            }
            position++;
            continue;
        }
        
        // Skip comments
        if (position + 1 < source.length() && source[position] == '/' && source[position + 1] == '/') {
            while (position < source.length() && source[position] != '\n') {
                position++;
            }
            continue;
        }
        
        int startCol = column;
        
        // Identifiers and Keywords
        if (std::isalpha(source[position]) || source[position] == '_') {
            std::string word;
            while (position < source.length() && (std::isalnum(source[position]) || source[position] == '_')) {
                word += source[position];
                position++;
                column++;
            }
            
            if (isKeyword(word)) {
                tokens.push_back({word, word, line, startCol});
            } else {
                tokens.push_back({"IDENTIFIER", word, line, startCol});
            }
            continue;
        }
        
        // Numbers
        if (std::isdigit(source[position])) {
            std::string num;
            while (position < source.length() && std::isdigit(source[position])) {
                num += source[position];
                position++;
                column++;
            }
            tokens.push_back({"NUMBER", num, line, startCol});
            continue;
        }
        
        // Two-character operators
        if (position + 1 < source.length()) {
            std::string twoChar = std::string(1, source[position]) + source[position + 1];
            if (twoChar == "==" || twoChar == "!=" || twoChar == "<=" || twoChar == ">=" || twoChar == "++") {
                tokens.push_back({twoChar, twoChar, line, startCol});
                position += 2;
                column += 2;
                continue;
            }
        }
        
        // Single character operators and punctuation
        char ch = source[position];
        std::string type;
        
        if (ch == '(') type = "LPAREN";
        else if (ch == ')') type = "RPAREN";
        else if (ch == '{') type = "LBRACE";
        else if (ch == '}') type = "RBRACE";
        else if (ch == ';') type = "SEMICOLON";
        else if (ch == '=') type = "ASSIGN";
        else if (ch == '+') type = "PLUS";
        else if (ch == '-') type = "MINUS";
        else if (ch == '*') type = "STAR";
        else if (ch == '/') type = "SLASH";
        else if (ch == '<') type = "LT";
        else if (ch == '>') type = "GT";
        else if (ch == '!') type = "NOT";
        else if (ch == ',') type = "COMMA";
        else {
            position++;
            column++;
            continue;
        }
        
        tokens.push_back({type, std::string(1, ch), line, startCol});
        position++;
        column++;
    }
    
    return tokens;
}
