#include <iostream>
#include <fstream> 
#include <sstream>
#include "ast.h"

int main(int argc, char** argv) {
    if(argc < 2){
        std::cerr <<  "Usage: rtlopt <input.v>\n";
        return 1;
    }


    std::ifstream in(argv[1]);
    std::stringstream buffer;

    buffer << in.rdbuf();
    std::string text = buffer.str();

    Module m = parse_verilog(text);
    auto graph = build_graph(m);
    //dead_code_elimination(graph);
    emit_verilog(graph);

    std::cout<< "File content read successfully." << std::endl;


    return 0;
}