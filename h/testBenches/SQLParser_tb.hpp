#ifndef SQLPARSER_TB_HPP
#define SQLPARSER_TB_HPP
#include "SQLParser.hpp"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

class SQLParserTestbench {
public:
    static void run();
private:
    static void printQuery(const Query& q);
};

#endif