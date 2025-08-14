#COMP = g++-9
COMP = g++-9.3.0

OBJS = simulator.o AlgorithmRegistration.o AlgorithmRegistrar.o ship_route.o ErrorHandler.o utils.o pos_manager.o cargo_data.o  travel.o ship_plan.o simulation.o op.o logger.o
# DEP_OBJS += op.o
EXEC = simulator
CPP_COMP_FLAG = -std=c++2a -g -Wall -Wextra -Werror -pedantic-errors -DNDEBUG 
CPP_LINK_FLAG = -ldl -export-dynamic -lstdc++fs -pthread  #(-rdynamic) 

$(EXEC): $(OBJS)
	$(COMP) $(OBJS) $(CPP_LINK_FLAG) -o $@ 
	
AlgorithmRegistrar.o: AlgorithmRegistrar.cpp #put dependencies here!
	$(COMP) $(CPP_COMP_FLAG) -c $*.cpp

AlgorithmRegistration.o: AlgorithmRegistration.cpp #put dependencies here!
	$(COMP) $(CPP_COMP_FLAG) -c $*.cpp

op.o: ../common/src/op.cpp
		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp

logger.o: ../common/src/logger.cpp
		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp
#use g++ -MM simulator.cpp to see dependencies
simulator.o: simulator.cpp #put dependencies here!
	$(COMP) $(CPP_COMP_FLAG) -c $*.cpp

ship_route.o: ../common/src/ship_route.cpp
		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp
# algorithm.o: ../common/src/algorithm.cpp
# 		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp
# basic_algorithm.o: ../common/src/basic_algorithm.cpp
# 		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp

pos_manager.o: ../common/src/pos_manager.cpp
		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp
		
ErrorHandler.o: ../common/src/ErrorHandler.cpp
	    $(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp
utils.o: ../common/src/utils.cpp
		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp

cargo_data.o: ../common/src/cargo_data.cpp
		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp
# weight_balance_calculator.o: ../common/src/weight_balance_calculator.cpp
# 		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp

travel.o: ../common/src/travel.cpp
		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp
ship_plan.o: ../common/src/ship_plan.cpp
		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp
simulation.o: ../common/src/simulation.cpp
		$(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp
# main.o: ../common/src/main.cpp
		# $(COMP) $(CPP_COMP_FLAG) -c ../common/src/$*.cpp



	
clean:
	rm -f $(OBJS) $(EXEC)
