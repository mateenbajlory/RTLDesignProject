
#ifndef AST_H
#define AST_H
#pragma once 
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <iostream>

struct Wire {
    std::string name; 
};

struct Assign{
    std::string lhs; 
    std::string rhs; 
};

struct Module {
    std::string name; 
    std::vector<Wire> wires; 
    std::vector<Assign> assigns; 
};

/**
 * Parse Verilog code into AST
 */
Module parse_verilog(const std::string & text ){
    Module module;

    std::istringstream iss(text);
    std::string token;

    while(iss >> token){
        if(token == "module"){
            iss >> module.name;
        }
        else if(token == "wire"){
            Wire wire;
            iss >> wire.name;
            wire.name.pop_back(); // remove;
            module.wires.push_back(wire);
        }
        else if(token == "assign"){
            Assign assign;
            iss >> assign.lhs; // a;
            iss >> token; // =;
            iss >> assign.rhs; // b;

            assign.rhs.pop_back(); 
            module.assigns.push_back(assign);
        }
    }

    return module;
}

/**
 * Build graph from AST
 */

 struct Node{
    std::string name; 
    std::vector<Node*> inputs; 
    std::vector<Node*> outputs;
 };

/**
 * Builds directed graph of RTL from AST
 */
std::unordered_map<std::string, Node *> build_graph(Module & module){

    std::unordered_map<std::string ,Node *> nodes;

    for(auto & w : module.wires){
        nodes[w.name] = new Node {w.name};
    }

    for(auto& a : module.assigns){
        Node * lhs = nodes[a.lhs];
        Node * rhs = nodes [a.rhs];
        rhs-> outputs.push_back(lhs);
        lhs-> inputs. push_back(rhs);
    }
    return nodes;
}
/**
 * hardware optimizing pass
 */
void dead_code_elimination(std::unordered_map<std::string, Node*> & nodes){
    for(auto it = nodes.begin(); it != nodes.end();){
        if(it-> second-> outputs.empty()){
            it = nodes.erase(it);
        } else {
            ++it;
        }
    }
}

/**
 * Emit verilog from graph
 */
void emit_verilog(std::unordered_map<std::string, Node *> & nodes){
    std::cout<< "module out; \n";
    for(auto & [name, n] : nodes) std::cout<< "wire " << name << ";\n" ;

    for(auto & [name, n] : nodes){
        for(auto out : n-> outputs){
            std::cout << "assign " << out-> name << " = " << name <<  ";\n";

        }
    }

    std::cout<< "endmodule\n";
}

#endif