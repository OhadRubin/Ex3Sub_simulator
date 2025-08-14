#include <iostream>
#include "AlgorithmRegistrar.h"
#include <stdlib.h>
#include <string>
#include <vector>
#include <regex>
#include <string>
#include <iostream>
#include <experimental/filesystem>
#include "../common/headers/utils.hpp"
#include "../common/headers/simulation.hpp"
#include "../common/headers/logger.hpp"

namespace fs = std::experimental::filesystem;

class InputParser{
    public:
        InputParser (int argc, const char **argv){
            for (int i=1; i < argc; ++i)
                this->tokens.push_back(std::string(argv[i]));
        }
        const std::string& getCmdOption(const std::string &option) const{
            std::vector<std::string>::const_iterator itr;
            itr =  std::find(this->tokens.begin(), this->tokens.end(), option);
            if (itr != this->tokens.end() && ++itr != this->tokens.end()){
                return *itr;
            }
            static const std::string empty_string("");
            return empty_string;
        }
        bool cmdOptionExists(const std::string &option) const{
            return std::find(this->tokens.begin(), this->tokens.end(), option)
                   != this->tokens.end();
        }
    private:
        std::vector <std::string> tokens;
};


int main(int argc, char const **argv){ 
	
	auto& registrar = AlgorithmRegistrar::getInstance();
	bool debug = false;
	InputParser input(argc, argv);
	std::string algorithm_path;
	std::string output_path;
	std::string travel_path;
	std::string n_threads_str;
	int n_threads=1;
	if(input.cmdOptionExists("-output")){
		output_path = input.getCmdOption("-output");
	}
		
	else{
		if(!debug){
			output_path = fs::current_path().c_str();
		} else { output_path = "../outputs";}
		
		
	}

	SimResultsLogger logger{output_path};
	if(input.cmdOptionExists("-num_threads")){
		n_threads_str = input.getCmdOption("-num_threads");
		if(is_number(n_threads_str)){
			n_threads = std::stoi(n_threads_str);
			if(n_threads<1){
				std::cout << "please pass num_threads>0 " << "\n";	
			}
			
		}
		
	}
		 

	if(input.cmdOptionExists("-travel_path"))
		 travel_path = input.getCmdOption("-travel_path");
	else{
		if(!debug){
			
			logger.add_errors("fatal error: no travel_path provided");
			logger.write_results();
			return EXIT_FAILURE;
		}
		else{
			travel_path = "../travels";
		}
	}
	if(input.cmdOptionExists("-algorithm_path"))
		algorithm_path = input.getCmdOption("-algorithm_path");
	else
		if(debug){
			algorithm_path = "../algorithm";
		}
		else{
			algorithm_path = fs::current_path().c_str();
		}
	

		
	for (auto entry : fs::directory_iterator(algorithm_path)){
		auto& alg_path = entry.path();
		std::string  alg_name = get_1st_match(alg_path.filename().c_str(), "(\\S*)\\.so");
		if(alg_name.length()>0){
			std::string error;
			if (!registrar.loadAlgorithmFromFile(alg_path.c_str(),alg_name, error)) {
				logger.add_errors(error);
			}
		}
	}
	Simulation sim(travel_path,output_path);
	if(registrar.get_factories().size()>0){
		sim.run(registrar,logger,n_threads);
	}
	logger.write_results();
	return EXIT_SUCCESS;
}
