#include <stdio.h>
#include <algorithm>
#include <iostream>
#include <set>
#include <vector>
#include <string>
#include <cctype>

#include "src/InconsistencyMeasureASP.h"
#include "src/Parser.h"
#include "src/Utils.h"


static void PrintCmdHelp()
{
    std::cerr << "Call im-app with 3 arguments: ./im-app <file> <im>" << std::endl
              << "'file' is a path to a  knowledge base file" << std::endl
              << "'im' is the name of an inconsistency measure" << std::endl
              << "possible 'im' values: t, a" << std::endl;
}


int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        PrintCmdHelp();
        return -1;
    }
    std::string measure = argv[2];
    std::transform(measure.begin(), measure.end(), measure.begin(), ::tolower);
    std::set<std::string> measures = {"t", "a"};
    if (measures.find(measure) == measures.end())
    {
        std::cerr << "Error: " << measure << " is not a valid inconsistency measure" << std::endl;
        return -1;
    }


    std::string file = argv[1];
    Kb kb = Parser::parseFile(file);

    ImSettings config;
    config.measure_name = measure;

    double result {};

    result = get_inconsistency_value(kb, config);

    std::string result_string = std::to_string(result);
    if (result == -1)
    {
      result_string = "INF";
    }

    std::cout << result_string << std::endl;

    return 0;
}
