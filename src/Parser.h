#pragma once

#include "Formula.h"
#include "Kb.h"
#include <vector>
#include <string>

class Parser {

public:

    std::shared_ptr<Formula> parse(const std::string& input);
    
    static Kb parseFile(const std::string& filename);

private:

    std::vector<std::string> tokens;
    size_t pos = 0;

    void tokenize(const std::string& input);

    std::string peek();
    std::string consume();
    bool match(const std::string& t);
    void expect(const std::string& t);

    std::shared_ptr<Formula> parseFormula();
    std::shared_ptr<Formula> parseImplication();
    std::shared_ptr<Formula> parseDisjunction();
    std::shared_ptr<Formula> parseConjunction();
    std::shared_ptr<Formula> parseUnary();
    std::shared_ptr<Formula> parseTemporal();
    std::shared_ptr<Formula> parsePrimary();
    std::shared_ptr<Formula> parseAtom();

    Interval parseInterval();

    CompType parseComparator(const std::string& s);
};