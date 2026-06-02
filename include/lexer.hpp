#ifndef LEXER_HPP
#define LEXER_HPP

#include "token.hpp"

class Lexer {
private:
    std::string file;
    std::string code;
    int index;
    int character;
    int line;
    int column;
    std::string buffer;

public:
    Lexer(std::string &file, std::string &code);
    void next();
    auto scan() -> Token;
};

#endif
