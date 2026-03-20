#include <sstream>
#include <set>
#include <vector>
#include <iostream>

#include "Utils.h"
#include "Parser.h"
#include "InconsistencyMeasureASP.h"
#include <clingo.hh>


std::string add_atom_rules(Kb& kb);

void stl_to_asp(Formula& formula, std::string formula_name, std::string& rules);

std::string add_allowed_vals_global(const Kb& kb);
std::string add_allowed_vals(const Kb& kb);

int time_based_measure_STL(Kb& kb);
int area_based_measure_STL(Kb& kb);
