#ifndef PLFORMULA_H
#define PLFORMULA_H

#include <memory>
#include <set>
#include <string>
#include <vector>


enum class NodeType {
    ATOM,
    NOT,
    AND,
    OR,
    IMPLIES,
    IFF,
    G,
    F,
    U
};

enum class CompType {
    LT,
    LE,
    EQ,
    GE,
    GT
};

struct Interval {
    int lower;
    int upper;
};



class Formula {
public:

    NodeType type;

    std::shared_ptr<Formula> left = nullptr;
    std::shared_ptr<Formula> right = nullptr;

    Interval interval;

    std::string variable;
    CompType comparator;
    int value = 0;

    bool isAtom() const {
        return type == NodeType::ATOM;
    }

    bool isUnary() const {
        return type == NodeType::NOT ||
               type == NodeType::G ||
               type == NodeType::F;
    }

    bool isBinary() const {
        return type == NodeType::AND ||
               type == NodeType::OR ||
               type == NodeType::IMPLIES ||
               type == NodeType::IFF ||
               type == NodeType::U;
    }

    std::string toString() const;
};

#endif /* FORMULA_H */