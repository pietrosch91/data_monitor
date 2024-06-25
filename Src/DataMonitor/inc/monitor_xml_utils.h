#ifndef _MONITOR_XML_UTILS
#define _MONITOR_XML_UTILS

#include "pugixml.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <sstream>
#include <fstream>


struct expr_evaluator{
    std::string out_name;
    std::string expr;
};


bool node_is_leaf(const pugi::xml_node &nd);
bool node_is_keyword(const pugi::xml_node &nd);
bool recursive_check(const char* nodetofind,const pugi::xml_node &nd);
bool has_keyword_child(const pugi::xml_node &nd);
std::string xml_replaceall(std::string orig,std::string query,std::string replace);

std::vector<std::string> parse_qtxt(std::string qtext);
bool parse_qval_element(std::string qtext,std::vector<int> *vout);
std::vector<std::string> parse_qval(std::string qtext);

void generate(const pugi::xml_node &nd,const std::vector<std::string> query,const std::vector<std::string> replace,std::vector<expr_evaluator> evals,std::ostream &os);
void generate_many(const pugi::xml_node &nd,const std::vector<std::string> queries,const std::vector<std::vector<std::string>> replace,std::vector<expr_evaluator> evals,std::ostream &os);
void generate_node(const pugi::xml_node &nd,std::ostream &os);

std::string print_opener(const pugi::xml_node &nd,std::ostream &os);

void my_recursive_print(const pugi::xml_node &nd, std::ostream &os);

std::string apply_all_generators(std::string input);
pugi::xml_document load_and_parse(const char* file);


#endif
