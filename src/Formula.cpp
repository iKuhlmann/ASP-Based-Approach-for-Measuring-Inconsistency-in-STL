#include "Formula.h"

#include <sstream>

std::string Formula::toString() const {

    switch(type) {

        case NodeType::ATOM: {

            std::string comp;

            switch(comparator) {
                case CompType::LT: comp = "<"; break;
                case CompType::LE: comp = "<="; break;
                case CompType::EQ: comp = "="; break;
                case CompType::GE: comp = ">="; break;
                case CompType::GT: comp = ">"; break;
            }

            return "(" + variable + " " + comp + " " + std::to_string(value) + ")";
        }

        case NodeType::NOT:
            return "(! " + left->toString() + ")";

        case NodeType::AND:
            return "(" + left->toString() + " && " + right->toString() + ")";

        case NodeType::OR:
            return "(" + left->toString() + " || " + right->toString() + ")";

        case NodeType::IMPLIES:
            return "(" + left->toString() + " => " + right->toString() + ")";

        case NodeType::IFF:
            return "(" + left->toString() + " <=> " + right->toString() + ")";

        case NodeType::G:
            return "<G>[" + std::to_string(interval.lower) + "," +
                   std::to_string(interval.upper) + "] "
                   + left->toString();

        case NodeType::F:
            return "<F>[" + std::to_string(interval.lower) + "," +
                   std::to_string(interval.upper) + "] "
                   + left->toString();

        case NodeType::U:
            return "(" + left->toString() +
                   " <U>[" + std::to_string(interval.lower) + "," +
                   std::to_string(interval.upper) + "] "
                   + right->toString() + ")";
    }

    return "";
}

