#include "../include/lexer.hpp"
#include "../include/logger.hpp"
#include "../include/parser.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>

auto main(int argc, char *argv[]) -> int {
    std::vector<std::string> sources;
    sources.reserve(argc);
    for (int i = 1; i < argc; i++) {
        sources.emplace_back(argv[i]);
    }

    std::map<std::string, TypeDeclarationNode> typeDeclarations;
    std::map<std::string, FunctionDeclarationNode> functionDeclarations;
    for (auto &source : sources) {
        std::ifstream file(source);
        if (!file) {
            std::cerr << "Failed to open file " << source << std::endl;
            return EXIT_FAILURE;
        }
        std::vector<std::string> lines;
        std::string line;
        std::string code;
        while (std::getline(file, line)) {
            lines.emplace_back(line);
            code += line;
            code.push_back('\n');
        }
        Logger::get().setLines(source, lines);

        auto lexer = Lexer(source, code);
        std::vector<Token> tokens;
        Token token;
        while (token.type != TokenType::END_OF_FILE) {
            token = lexer.scan();
            if (token.type == TokenType::UNDEFINED) {
                if (Logger::get().hasErrors()) {
                    Logger::get().dumpErrors();
                }
                return EXIT_FAILURE;
            }
            tokens.push_back(token);
        }

        auto parser = Parser(tokens);
        if (!parser.parse(typeDeclarations, functionDeclarations)) {
            if (Logger::get().hasErrors()) {
                Logger::get().dumpErrors();
            }
            return EXIT_FAILURE;
        }
    }

    // Initialize Symbol Table
    auto globalSymbolTable = std::make_shared<GlobalSymbolTable>();
    for (auto &[typeName, typeDeclaration] : typeDeclarations) {
        auto key = typeName;
        auto value = typeDeclaration->getType()->getCopy();
        if (typeDeclaration->isStructuralOrNominal() == StructuralOrNominal::Structural) {
            globalSymbolTable->insertStructuralType(key, value);
        } else if (typeDeclaration->isStructuralOrNominal() == StructuralOrNominal::Nominal) {
            globalSymbolTable->insertNominalType(key, value);
        }
    }
    globalSymbolTable->insertSystemFunctions();
    for (auto &[functionName, functionDeclaration] : functionDeclarations) {
        auto key = functionName;
        auto value = functionDeclaration->getType()->getCopy();
        globalSymbolTable->insertFunction(key, value);
    }
    LocalSymbolTableNode rootParent = nullptr;
    auto localSymbolTable = LocalSymbolTable::createLocalSymbolTable(rootParent);

    // Verify Type Declarations
    for (auto &[typeName, typeDeclarationNode] : typeDeclarations) {
        GlobalSymbolTableReference _globalSymbolTable = globalSymbolTable;
        LocalSymbolTableReference _localSymbolTable = localSymbolTable;
        if (!typeDeclarationNode->analyzeSemantics(_globalSymbolTable, _localSymbolTable)) {
            if (Logger::get().hasErrors()) {
                Logger::get().dumpErrors();
            }
            return EXIT_FAILURE;
        }
    }

    // Verify Function Declarations
    for (auto &[functionName, functionDeclarationNode] : functionDeclarations) {
        GlobalSymbolTableReference _globalSymbolTable = globalSymbolTable;
        LocalSymbolTableReference _localSymbolTable = localSymbolTable;
        if (!functionDeclarationNode->analyzeSemantics(_globalSymbolTable, _localSymbolTable)) {
            if (Logger::get().hasErrors()) {
                std::cout << functionDeclarationNode->generateTreeDiagram("", true) << std::endl;
                std::cout << functionDeclarationNode->generateSourceCode() << std::endl;
                Logger::get().dumpErrors();
            }
            return EXIT_FAILURE;
        }
    }

    // Verify Declared Types
    if (!localSymbolTable->verifyTypes(globalSymbolTable)) {
        if (Logger::get().hasErrors()) {
            Logger::get().dumpErrors();
        }
        return EXIT_FAILURE;
    }

    // DEBUG: PRETTY PRINT ABSTRACT SYNTAX TREE
    std::cout << std::endl;
    for (auto &[typeName, typeDeclaration] : typeDeclarations) {
        std::cout << typeDeclaration->generateTreeDiagram("", true);
        std::cout << std::endl;
    }
    for (auto &[functionName, functionDeclaration] : functionDeclarations) {
        std::cout << functionDeclaration->generateTreeDiagram("", true);
        std::cout << std::endl;
    }

    // DEBUG: PRINT FORMATTED SOURCE CODE
    std::cout << std::endl;
    for (auto &[typeName, typeDeclaration] : typeDeclarations) {
        std::cout << typeDeclaration->generateSourceCode() << std::endl;
        std::cout << std::endl;
    }
    for (auto &[functionName, functionDeclaration] : functionDeclarations) {
        std::cout << functionDeclaration->generateSourceCode() << std::endl;
        std::cout << std::endl;
    }

    // Generate Intermediate Representation
    std::vector<Function> intermediateRepresentations;
    for (auto &[functionName, functionDeclaration] : functionDeclarations) {
        GlobalSymbolTableReference _globalSymbolTable = globalSymbolTable;
        intermediateRepresentations.emplace_back(functionDeclaration->generateIntermediateRepresentation(_globalSymbolTable));
    }

    // DEBUG: PRINT INTERMEDIATE REPRESENTATION
    std::cout << std::endl;
    for (auto &intermediateRepresentation : intermediateRepresentations) {
        std::cout << intermediateRepresentation.getStringRepresentation() << std::endl;
    }

    return EXIT_SUCCESS;
}
