#include "STLMeasuresASP.h"


std::string compToAsp(CompType c)
{
    switch(c)
    {
        case CompType::LT: return "smaller";
        case CompType::LE: return "smallerEq";
        case CompType::EQ: return "equal";
        case CompType::GE: return "greaterEq";
        case CompType::GT: return "greater";
    }

    return "";
}


void stl_to_asp(std::shared_ptr<Formula> formula,
                const std::string& name,
                std::string& rules)
{
    if (!formula) return;

    switch(formula->type)
    {

        case NodeType::ATOM:
        {
            std::string pred = compToAsp(formula->comparator);

            rules += pred + "(" +
                     name + "," +
                     formula->variable + "," +
                     std::to_string(formula->value) +
                     ").";

            return;
        }

        case NodeType::NOT:
        {
            std::string child = name + "_1";

            rules += "negation(" + name + "," + child + ").";

            stl_to_asp(formula->left, child, rules);
            return;
        }

        case NodeType::AND:
        {
            std::string left = name + "_1";
            std::string right = name + "_2";

            rules += "conjunction(" + name + "," +
                     left + "," + right + ").";

            stl_to_asp(formula->left, left, rules);
            stl_to_asp(formula->right, right, rules);
            return;
        }

        case NodeType::OR:
        {
            std::string left = name + "_1";
            std::string right = name + "_2";

            rules += "disjunction(" + name + "," +
                     left + "," + right + ").";

            stl_to_asp(formula->left, left, rules);
            stl_to_asp(formula->right, right, rules);
            return;
        }

        case NodeType::IMPLIES:
        {
            std::string left = name + "_1";
            std::string right = name + "_2";

            rules += "implication(" + name + "," +
                     left + "," + right + ").";

            stl_to_asp(formula->left, left, rules);
            stl_to_asp(formula->right, right, rules);
            return;
        }

        case NodeType::IFF:
        {
            std::string left = name + "_1";
            std::string right = name + "_2";

            rules += "equivalence(" + name + "," +
                     left + "," + right + ").";

            stl_to_asp(formula->left, left, rules);
            stl_to_asp(formula->right, right, rules);
            return;
        }

        case NodeType::G:
        {
            std::string child = name + "_1";

            rules += "globally(" + name + "," +
                     child + "," +
                     std::to_string(formula->interval.lower) + "," +
                     std::to_string(formula->interval.upper) +
                     ").";

            stl_to_asp(formula->left, child, rules);
            return;
        }

        case NodeType::F:
        {
            std::string child = name + "_1";

            rules += "eventually(" + name + "," +
                     child + "," +
                     std::to_string(formula->interval.lower) + "," +
                     std::to_string(formula->interval.upper) +
                     ").";

            stl_to_asp(formula->left, child, rules);
            return;
        }

        case NodeType::U:
        {
            std::string left = name + "_1";
            std::string right = name + "_2";

            rules += "until(" + name + "," +
                     left + "," +
                     right + "," +
                     std::to_string(formula->interval.lower) + "," +
                     std::to_string(formula->interval.upper) +
                     ").";

            stl_to_asp(formula->left, left, rules);
            stl_to_asp(formula->right, right, rules);
            return;
        }
    }
}

std::string encode_kb_to_asp(const Kb& kb)
{
    std::string rules;

    int counter = 1;

    for (auto f : kb.getFormulas())
    {
        std::string name = "phi_" + std::to_string(counter);

        stl_to_asp(f, name, rules);

        counter++;
    }

    return rules;
}

std::string add_allowed_vals_global(const Kb& kb){
    auto [minV,maxV] = kb.getMinMaxValuesGlobal();
    minV -= 1;
    maxV += 1;
    return "allowedVal(" + std::to_string(minV) + ".." + std::to_string(maxV) + ").";
}

std::string add_allowed_vals(const Kb& kb)
{
    std::string rules;

    auto ranges = kb.getMinMaxValues();

    for(const auto& [var,range] : ranges)
    {
        int minV = range.first - 1;
        int maxV = range.second + 1;

        rules += "allowedVal(" + var + "," +
                 std::to_string(minV) + ".." +
                 std::to_string(maxV) + ").";
    }

    return rules;
}


std::string encode_kb_elements(const Kb& kb)
{
    std::string rules = "";

    int counter = 1;

    for (auto f : kb.getFormulas())
    {
        std::string name = "phi_" + std::to_string(counter);
        rules += "kbElement(" + name + ").";

        stl_to_asp(f, name, rules);

        counter++;
    }

    return rules;
}

std::string get_base_program_STL(std::string kb_rules){

    std::string rules = "";

    // set evaluation times:
    //      for KB elements:
    rules += "evalTime(F,0) :- kbElement(F), time(0).";
    //      for G:
    if(kb_rules.find("globally") != std::string::npos){
        rules+= "evalTime(G,T) :- globally(F,G,X1,X2), globally(G,_,_,_), time(T), evalTime(F,Te), T >= Te + X1, T <= Te + X2.";
        if(kb_rules.find("eventually") != std::string::npos){
            rules += "evalTime(G,T) :- globally(F,G,X1,X2), eventually(G,_,_,_), time(T), evalTime(F,Te), T >= Te + X1, T <= Te + X2.";
        }
        if(kb_rules.find("until") != std::string::npos){
            rules += "evalTime(G,T) :- globally(F,G,X1,X2), until(G,_,_,_,_), time(T), evalTime(F,Te), T >= Te + X1, T <= Te + X2.";
        }
        if(kb_rules.find("conjunction") != std::string::npos){
            rules += "evalTime(G,T) :- globally(F,G,X1,X2), conjunction(G,_,_), time(T), evalTime(F,Te), T >= Te + X1, T <= Te + X2.";
        }
    }
    //      for F:
    if(kb_rules.find("eventually") != std::string::npos){
        rules += "evalTime(G,T) :- eventually(F,G,X1,X2), eventually(G,_,_,_), time(T), evalTime(F,Te), T >= Te + X1, T <= Te + X2.";
        if(kb_rules.find("globally") != std::string::npos){
            rules += "evalTime(G,T) :- eventually(F,G,X1,X2), globally(G,_,_,_), time(T), evalTime(F,Te), T >= Te + X1, T <= Te + X2.";
        }
        if(kb_rules.find("until") != std::string::npos){
            rules += "evalTime(G,T) :- eventually(F,G,X1,X2), until(G,_,_,_,_), time(T), evalTime(F,Te), T >= Te + X1, T <= Te + X2.";
        }
        if(kb_rules.find("conjunction") != std::string::npos){
            rules += "evalTime(G,T) :- eventually(F,G,X1,X2), conjunction(G,_,_), time(T), evalTime(F,Te), T >= Te + X1, T <= Te + X2.";
        }
    }
    //      for U:
    if(kb_rules.find("until") != std::string::npos){
        rules += "evalTime(G,T) :- until(F,G,_,X1,X2), conjunction(G,_,_), time(T), evalTime(F,Te), T >= Te + X1, T <= Te + X2.";
        rules += "evalTime(H,T) :- until(F,_,H,X1,X2), conjunction(H,_,_), time(T), evalTime(F,Te), T >= Te + X1, T <= Te + X2.";
    }
    //      for conjunction:
    if(kb_rules.find("conjunction") != std::string::npos){
        rules += "evalTime(G,T) :- conjunction(F,G,_), conjunction(G,_,_), evalTime(F,T).";
        rules += "evalTime(H,T) :- conjunction(F,_,H), conjunction(H,_,_), evalTime(F,T).";
        if(kb_rules.find("globally") != std::string::npos){
            rules += "evalTime(G,T) :- conjunction(F,G,_), globally(G,_,_,_), evalTime(F,T).";
            rules += "evalTime(H,T) :- conjunction(F,_,H), globally(H,_,_,_), evalTime(F,T).";
        }
        if(kb_rules.find("eventually") != std::string::npos){
            rules += "evalTime(G,T) :- conjunction(F,G,_), eventually(G,_,_,_), evalTime(F,T).";
            rules += "evalTime(H,T) :- conjunction(F,_,H), eventually(H,_,_,_), evalTime(F,T).";
        }
        if(kb_rules.find("until") != std::string::npos){
            rules += "evalTime(G,T) :- conjunction(F,G,_), until(G,_,_,_,_), evalTime(F,T).";
            rules += "evalTime(H,T) :- conjunction(F,_,H), until(H,_,_,_,_), evalTime(F,T).";
        }
    }

    // Define the semantics of each operator:
    //       conjunction:
    if(kb_rules.find("conjunction") != std::string::npos){
        rules += "truthVal(F,T,t) :- conjunction(F,G,H), evalTime(F,T), truthVal(G,T,t), truthVal(H,T,t).";
        rules += "truthVal(F,T,f) :- conjunction(F,_,_), evalTime(F,T), not truthVal(F,T,t).";
    }
    //       globally:
    if(kb_rules.find("globally") != std::string::npos){
        rules += "truthVal(F, Ti, t) :- globally(F, G, X1, X2), evalTime(F,Ti), X{truthVal(G, T, t): time(T), T >= Ti + X1, T <= Ti + X2}X, finalStep(M), Ti + X2 <= M, X = X2 - X1 + 1.";
        rules += "truthVal(F, Ti, f) :- globally(F, _, X1, X2), evalTime(F,Ti), not truthVal(F, Ti, t).";
    }
    //       eventually:
    if(kb_rules.find("eventually") != std::string::npos){
        rules += "truthVal(F, Ti, t) :- eventually(F, G, X1, X2), evalTime(F,Ti), 1{truthVal(G, T, t): time(T), T >= Ti + X1, T <= Ti + X2}, finalStep(M), Ti + X2 <= M."; 
        rules += "truthVal(F, Ti, f) :- eventually(F, _, X1, X2), evalTime(F,Ti), not truthVal(F, Ti, t).";
    }
    //       until:
    if(kb_rules.find("until") != std::string::npos){
        rules += "truthVal(F, Ti, t) :- until(F, G, H, X1, X2), evalTime(F,Ti), time(Tj), Tj > Ti + X1, Tj <= Ti + X2, finalStep(M), Ti + X2 <= M, truthVal(H, Tj, t), X{truthVal(G, T, t) : time(T), T >= Ti + X1, T < Tj}X, X = Tj - X1."; 
        rules += "truthVal(F, Ti, f) :- until(F, _, _, X1, X2), evalTime(F,Ti), not truthVal(F, Ti, t).";
    }
    //       arithmetic operators:
    if(kb_rules.find("smaller(") != std::string::npos){
        rules += "atom(A) :- smaller(_,A,_).";
        rules += "truthVal(F, T, t) :- smaller(F, A, N), time(T), interval(A, T, V1, _), V1 < N.";
        rules += "truthVal(F, T, f) :- smaller(F, _, N), time(T), not truthVal(F, T, t).";
    }

    if(kb_rules.find("smallerEq") != std::string::npos){
        rules += "atom(A) :- smallerEq(_,A,_).";
        rules += "truthVal(F, T, t) :- smallerEq(F, A, N), time(T), interval(A, T, V1, _), V1 <= N.";
        rules += "truthVal(F, T, f) :- smallerEq(F, _, N), time(T), not truthVal(F, T, t).";
    }

    if(kb_rules.find("greater(") != std::string::npos){
        rules += "atom(A) :- greater(_,A,_).";
        rules += "truthVal(F, T, t) :- greater(F, A, N), time(T), interval(A, T, _, V2), V2 > N.";
        rules += "truthVal(F, T, f) :- greater(F, _, N), time(T), not truthVal(F, T, t).";
    }

    if(kb_rules.find("greaterEq") != std::string::npos){
        rules += "atom(A) :- greaterEq(_,A,_).";
        rules += "truthVal(F, T, t) :- greaterEq(F, A, N), time(T), interval(A, T, _, V2), V2 >= N.";
        rules += "truthVal(F, T, f) :- greaterEq(F, _, N), time(T), not truthVal(F, T, t).";
    }

    if(kb_rules.find("equal") != std::string::npos){
        rules += "atom(A) :- equal(_,A,_).";
        rules += "truthVal(F, T, t) :- equal(F, A, N), time(T), interval(A, T, V1, V2), V1 <= N, V2 >= N.";
        rules += "truthVal(F, T, f) :- equal(F, _, N), time(T), not truthVal(F, T, t).";
    }

    // Integrity constraint:
    rules += ":- truthVal(F,T,f), kbElement(F), time(T).";

    // Calculate AffectedTimes(K):
    rules += "affectedTime(T) :- interval(_, T, V1, V2), time(T), V1 != V2.";

    return rules;

}


int time_based_measure_STL(Kb& kb){

    // Check if KB is empty:
    if(kb.size() == 0){
        return 0;
    }

    else{

        // initialize program string:
        std::string program = "";

        // set final state:
        int m = kb.getMaxTimeHorizon();
        program += "finalStep(" + std::to_string(m) + ").";
        program += "time(0..X):-finalStep(X).";

        // encode each formula in the KB:
        program += encode_kb_elements(kb);

        // get lower and upper bounds on possible values of atoms:
        program += add_allowed_vals(kb);

        // get other rules:
        program += get_base_program_STL(program);

        // Guessing part:
        program += "1{interval(A,T,V1,V2): allowedVal(A,V1), allowedVal(A,V2), V1<=V2}1 :- atom(A), time(T).";

        // Minimize statement:
        program += "#minimize{1,T:affectedTime(T)}.";

        // std::cout << program << std::endl;

        // let Clingo solve the problem; retrieve optimum:
        int opt = compute_optimum_with_inf(program);
        return opt;
    }

    return 0;
}


int area_based_measure_STL(Kb& kb){

    // Check if KB is empty:
    if(kb.size() == 0){
        return 0;
    }

    else{

        // initialize program string:
        std::string program = "";

        // set final state:
        int m = kb.getMaxTimeHorizon();
        program += "finalStep(" + std::to_string(m) + ").";
        program += "time(0..X):-finalStep(X).";

        // encode each formula in the KB:
        program += encode_kb_elements(kb);

        // get lower and upper bounds on possible values of atoms:
        program += add_allowed_vals(kb);

        // get other rules:
        program += get_base_program_STL(program);

        // Guessing part:
        program += "1{interval(A,T,V1,V2): allowedVal(A,V1), allowedVal(A,V2), V1<=V2}1 :- atom(A), time(T).";

        // Sum up all intervals for a given affected time step:
        program += "sumT(T,S) :- S = #sum{|V2-V1|,A: interval(A,T,V1,V2), atom(A)}, affectedTime(T).";

        // sum up all sums over all affected times:
        program += "totalSum(Ts) :- Ts = #sum{S,T: sumT(T,S), affectedTime(T)}.";

        // Minimize statement:
        program += "#minimize{S: totalSum(S)}.";

        // std::cout << program << std::endl;

        // let Clingo solve the problem; retrieve optimum:
        int opt = compute_optimum_with_inf(program);
        return opt;
    }

    return 0;
}


