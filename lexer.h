#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

// Token structure for lexical analysis
struct Token {
    std::string type;
    std::string value;
    int line;
    int column;
};

class Lexer {
public:
    Lexer(const std::string& source);
    std::vector<Token> tokenize();
    
private:
    std::string source;
    int position;
    int line;
    int column;
};

#endif // LEXER_H
