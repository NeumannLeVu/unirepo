CC        = gcc
CFLAGS    = -Wall -pedantic -ansi 
LIBS      = -lpthread  
CXX       = g++
CXXFLAGS  = -Wall -pedantic

TARGETS   = task_pt_01 task_pt_02 condvar_pt_01-solution\
            task_01 task_02 task_03 condvar_01-solution

all: $(TARGETS)

task_pt_01: task_pt_01.c
	$(CC) $(CFLAGS) -o $@ $< $(LIBS)

task_pt_02: task_pt_02.c
	$(CC) $(CFLAGS) -o $@ $< $(LIBS)

condvar_pt_01-solution: condvar_pt_01-solution.c
	$(CC) $(CFLAGS) -o $@ $< $(LIBS)

task_01: task_01.cpp
	$(CXX) -std=c++11 $(CXXFLAGS) -o $@ $< $(LIBS)

task_02: task_02.cpp
	$(CXX) -std=c++11 $(CXXFLAGS) -o $@ $< $(LIBS)

task_03: task_03.cpp
	$(CXX) -std=c++11 $(CXXFLAGS) -o $@ $< $(LIBS)

condvar_01-solution: condvar_01-solution.cpp 
	$(CXX) -std=c++11 $(CXXFLAGS) -o $@ $< $(LIBS)

clean:
	\rm -f $(TARGETS) *~ core

