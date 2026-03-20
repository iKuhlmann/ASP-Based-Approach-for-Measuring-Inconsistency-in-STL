#include "Kb.h"

void Kb::addFormula(std::shared_ptr<Formula> f)
{
    formulas.push_back(f);
}

const std::vector<std::shared_ptr<Formula>>& Kb::getFormulas() const
{
    return formulas;
}

size_t Kb::size() const
{
    return formulas.size();
}

std::set<std::string> Kb::getSignature() const
{
    std::set<std::string> sig;

    for (auto f : formulas)
        collectSignature(f, sig);

    return sig;
}

void Kb::collectSignature(std::shared_ptr<Formula> f,
                          std::set<std::string>& sig) const
{
    if (!f) return;

    if (f->type == NodeType::ATOM)
        sig.insert(f->variable);

    collectSignature(f->left, sig);
    collectSignature(f->right, sig);
}

std::pair<int,int> Kb::getMinMaxValuesGlobal() const
{
    int minVal = std::numeric_limits<int>::max();
    int maxVal = std::numeric_limits<int>::min();

    for (auto f : formulas)
        collectMinMaxGlobal(f, minVal, maxVal);

    return {minVal, maxVal};
}

void Kb::collectMinMaxGlobal(std::shared_ptr<Formula> f,
                       int& minVal,
                       int& maxVal) const
{
    if (!f) return;

    if (f->type == NodeType::ATOM)
    {
        if (f->value < minVal)
            minVal = f->value;

        if (f->value > maxVal)
            maxVal = f->value;
    }

    collectMinMaxGlobal(f->left, minVal, maxVal);
    collectMinMaxGlobal(f->right, minVal, maxVal);
}

void Kb::collectRanges(std::shared_ptr<Formula> f,
                       std::map<std::string,std::pair<int,int>>& ranges) const
{
    if (!f) return;

    if (f->type == NodeType::ATOM)
    {
        std::string var = f->variable;
        int value = f->value;

        if (ranges.find(var) == ranges.end())
        {
            ranges[var] = {value,value};
        }
        else
        {
            if (value < ranges[var].first)
                ranges[var].first = value;

            if (value > ranges[var].second)
                ranges[var].second = value;
        }
    }

    collectRanges(f->left, ranges);
    collectRanges(f->right, ranges);
}

std::map<std::string,std::pair<int,int>> Kb::getMinMaxValues() const
{
    std::map<std::string,std::pair<int,int>> ranges;

    for (auto f : formulas)
        collectRanges(f, ranges);

    return ranges;
}

int Kb::computeDepth(std::shared_ptr<Formula> f) const
{
    if (!f) return 0;

    switch(f->type)
    {
        case NodeType::ATOM:
            return 0;

        case NodeType::NOT:
            return computeDepth(f->left);

        case NodeType::AND:
        case NodeType::OR:
        case NodeType::IMPLIES:
        case NodeType::IFF:
        {
            int l = computeDepth(f->left);
            int r = computeDepth(f->right);
            return std::max(l, r);
        }

        case NodeType::G:
        case NodeType::F:
        {
            int sub = computeDepth(f->left);
            return f->interval.upper + sub;
        }

        case NodeType::U:
        {
            int l = computeDepth(f->left);
            int r = computeDepth(f->right);
            return f->interval.upper + std::max(l, r);
        }
    }

    return 0;
}

int Kb::getMaxTimeHorizon() const
{
    int maxDepth = 0;

    for (auto f : formulas)
    {
        int d = computeDepth(f);

        if (d > maxDepth)
            maxDepth = d;
    }

    return maxDepth;
}
