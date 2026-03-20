#pragma once

#include "Formula.h"
#include <vector>
#include <memory>
#include <string>
#include <set>
#include <limits>
#include <map>
#include <utility>

class Kb {

public:

    void addFormula(std::shared_ptr<Formula> f);

    const std::vector<std::shared_ptr<Formula>>& getFormulas() const;

    size_t size() const;

    std::set<std::string> getSignature() const;

    std::pair<int,int> getMinMaxValuesGlobal() const;

    std::map<std::string,std::pair<int,int>> getMinMaxValues() const;

    int computeDepth(std::shared_ptr<Formula> f) const;
    int getMaxTimeHorizon() const;

private:

    std::vector<std::shared_ptr<Formula>> formulas;

    void collectSignature(std::shared_ptr<Formula> f,
                          std::set<std::string>& sig) const;

    void collectMinMaxGlobal(std::shared_ptr<Formula> f,
                       int& minVal,
                       int& maxVal) const;
    
    void collectRanges(std::shared_ptr<Formula> f,
                       std::map<std::string,std::pair<int,int>>& ranges) const;
    
};