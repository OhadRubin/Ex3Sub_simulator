// AlgorithmRegistrar.cpp
#include "AlgorithmRegistrar.h"
#include <dlfcn.h>
#include <iostream>

void AlgorithmRegistrar::DlCloser::operator()(void *dlhandle) const noexcept 
{
	// std::cout << "Closing dl\n";
	dlclose(dlhandle);
}

AlgorithmRegistrar& AlgorithmRegistrar::getInstance()
{
	static AlgorithmRegistrar instance;
	return instance;
}

AlgorithmRegistrar::~AlgorithmRegistrar()
{
	// Remove all factories - before closing all handles!
	_factories.clear();
	_handles.clear();
	
	
}

bool AlgorithmRegistrar::loadAlgorithmFromFile(const char *file_path,std::string& alg_name, std::string& error)
{
		algo_name = alg_name;
		int size = _factories.size();
		DlHandler algo_handle(dlopen(file_path, RTLD_LAZY));
		if(size+1!=(int)_factories.size()){
			error = "Algorithm didn't register";
			return false;
		}


    	// Check if dlopen succeeded
    	if (algo_handle != nullptr) {
			// std::cout << file_path <<std::endl;
	    	_handles[file_path] = std::move(algo_handle);
        	return true;
    	}
		else{
			// std::cout << file_path << " fail" <<std::endl;
			// On error - TODO: need to handle other cases..
			const char *dlopen_error = dlerror();
			error = dlopen_error ? dlopen_error : "Failed to open shared object!";
			return false;
		}
    

}
