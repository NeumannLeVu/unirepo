# project: matrix calculator
# author : Le Vu Neumann
# date   : 08/06/2022
# source : video tutorial from ing. Jan Matousek https://www.youtube.com/watch?v=sPcmd5OvpCY&t=1277s

PROGRAM   = neumalev
# compile file.o
CXX       = g++
CXXFLAGS  = -g -Wall -pedantic -O3 -std=c++17
# linker (link all files.o)
LD        = g++
OBJDIR    = obj
SRCDIR    = src
DEPDIR    = dep
# get a list of all the cpp source files in a directory and its subdirectory by one level
SRC     = $(wildcard src/*.cpp src/*/*.cpp)
# patsubst source, target, pattern
OBJ     = $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SRC))
HEADERS = $(wildcard src/*.h src/*/*.h)
DEP     = $(patsubst $(SRCDIR)/%.cpp,$(DEPDIR)/%.d,$(SRC))

all: compile doc

compile: $(PROGRAM)

# $^ represent the dependencies $(OBJ)
# $@ represent the target $(PROGRAM)
$(PROGRAM): $(OBJ)
	$(LD) $^ -o $@

# at sign ("@") before a command will not show the command step to terminal
# @D the directory part of the file name of the target
# $< the first prerequisite required to create the output file
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) -c -o $@ $< $(CXXFLAGS)

clean:
	rm -f $(PROGRAM)
	rm -rf doc
	rm -rf $(OBJDIR)
	rm -rf $(DEPDIR)

doc: $(HEADERS)
	doxygen

run: compile
	./$(PROGRAM)

valgrind: compile
	valgrind -s ./$(PROGRAM)

count:
	wc -l $(SRC) $(HEADERS)

# what #include files are required and automatically generates that information into the .d file
$(DEPDIR)/%.d: $(SRCDIR)/%.cpp $(HEADERS)
	@mkdir -p $(@D)
	$(CXX) -MM $< -MT $(OBJDIR)/$*.o > $@

-include $(DEP)
