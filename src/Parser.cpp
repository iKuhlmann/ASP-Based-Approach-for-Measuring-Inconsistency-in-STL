#include "Parser.h"
#include <cstring>
#include <cctype>
#include <stdexcept>
#include <fstream>

using namespace std;

shared_ptr<Formula> Parser::parse(const string& input) {

    tokenize(input);
    pos = 0;

    return parseFormula();
}

void Parser::tokenize(const string& input) {

    tokens.clear();

    for (size_t i = 0; i < input.size();) {

        if (isspace(input[i])) {
            i++;
            continue;
        }

        if (input.substr(i,2) == "&&" ||
            input.substr(i,2) == "||" ||
            input.substr(i,2) == "<=" ||
            input.substr(i,2) == ">=") {

            tokens.push_back(input.substr(i,2));
            i += 2;
            continue;
        }

        if (input.substr(i,2) == "=>") {
            tokens.push_back("=>");
            i += 2;
            continue;
        }

        if (input.substr(i,3) == "<=>") {
            tokens.push_back("<=>");
            i += 3;
            continue;
        }

        if (input.substr(i,3) == "<G>" ||
            input.substr(i,3) == "<F>" ||
            input.substr(i,3) == "<U>") {

            tokens.push_back(input.substr(i,3));
            i += 3;
            continue;
        }

        if (strchr("()[],!<>=,", input[i])) {
            tokens.push_back(string(1,input[i]));
            i++;
            continue;
        }

        if (isdigit(input[i]) || input[i]=='-') {

            size_t start = i;
            i++;

            while (i<input.size() && isdigit(input[i])) i++;

            tokens.push_back(input.substr(start,i-start));
            continue;
        }

        if (isalpha(input[i])) {

            size_t start = i;

            while (i<input.size() && isalnum(input[i])) i++;

            tokens.push_back(input.substr(start,i-start));
            continue;
        }

        throw runtime_error("Unknown character in input");
    }
}

string Parser::peek() {

    if (pos >= tokens.size()) return "";
    return tokens[pos];
}

string Parser::consume() {

    return tokens[pos++];
}

bool Parser::match(const string& t) {

    if (peek() == t) {
        pos++;
        return true;
    }
    return false;
}

void Parser::expect(const string& t) {

    if (!match(t))
        throw runtime_error("Expected token: " + t);
}

shared_ptr<Formula> Parser::parseFormula() {

    return parseImplication();
}

shared_ptr<Formula> Parser::parseImplication() {

    auto left = parseDisjunction();

    while (true) {

        if (match("=>")) {

            auto node = make_shared<Formula>();
            node->type = NodeType::IMPLIES;
            node->left = left;
            node->right = parseDisjunction();

            left = node;
        }
        else if (match("<=>")) {

            auto node = make_shared<Formula>();
            node->type = NodeType::IFF;
            node->left = left;
            node->right = parseDisjunction();

            left = node;
        }
        else break;
    }

    return left;
}

shared_ptr<Formula> Parser::parseDisjunction() {

    auto left = parseConjunction();

    while (match("||")) {

        auto node = make_shared<Formula>();
        node->type = NodeType::OR;
        node->left = left;
        node->right = parseConjunction();

        left = node;
    }

    return left;
}

shared_ptr<Formula> Parser::parseConjunction() {

    auto left = parseUnary();

    while (match("&&")) {

        auto node = make_shared<Formula>();
        node->type = NodeType::AND;
        node->left = left;
        node->right = parseUnary();

        left = node;
    }

    return left;
}

shared_ptr<Formula> Parser::parseUnary() {

    if (match("!")) {

        auto node = make_shared<Formula>();
        node->type = NodeType::NOT;
        node->left = parseUnary();

        return node;
    }

    return parseTemporal();
}

shared_ptr<Formula> Parser::parseTemporal() {

    if (match("<G>")) {

        Interval i = parseInterval();

        auto node = make_shared<Formula>();
        node->type = NodeType::G;
        node->interval = i;
        node->left = parseUnary();

        return node;
    }

    if (match("<F>")) {

        Interval i = parseInterval();

        auto node = make_shared<Formula>();
        node->type = NodeType::F;
        node->interval = i;
        node->left = parseUnary();

        return node;
    }

    auto left = parsePrimary();

    if (match("<U>")) {

        Interval i = parseInterval();

        auto node = make_shared<Formula>();
        node->type = NodeType::U;
        node->interval = i;
        node->left = left;
        node->right = parseUnary();

        return node;
    }

    return left;
}

shared_ptr<Formula> Parser::parsePrimary() {

    if (match("(")) {

        if (isalpha(peek()[0]))
            return parseAtom();

        auto f = parseFormula();
        expect(")");
        return f;
    }

    throw runtime_error("Unexpected token");
}

shared_ptr<Formula> Parser::parseAtom() {

    string var = consume();

    string comp = consume();

    int value = stoi(consume());

    expect(")");

    auto node = make_shared<Formula>();

    node->type = NodeType::ATOM;
    node->variable = var;
    node->value = value;
    node->comparator = parseComparator(comp);

    return node;
}

Interval Parser::parseInterval() {

    expect("[");

    int l = stoi(consume());

    expect(",");

    int u = stoi(consume());

    expect("]");

    Interval i;
    i.lower = l;
    i.upper = u;

    return i;
}

CompType Parser::parseComparator(const string& s) {

    if (s == "<") return CompType::LT;
    if (s == "<=") return CompType::LE;
    if (s == "=") return CompType::EQ;
    if (s == ">=") return CompType::GE;
    if (s == ">") return CompType::GT;

    throw runtime_error("Unknown comparator");
}

Kb Parser::parseFile(const std::string& filename)
{
    std::ifstream file(filename) ;

    if (!file)
        throw std::runtime_error("Could not open file: " + filename);

    Parser parser;
    Kb kb;

    std::string line;

    while (std::getline(file, line))
    {
        if (line.empty())
            continue;

        auto formula = parser.parse(line);

        kb.addFormula(formula);
    }

    return kb;
}
