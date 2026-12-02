CC=g++ #Name of compiler
FLAGS=-std=c++20 -w #Compiler flags (the s makes it silent)
TARGETS=TestFiniteFunctions SampleFunctions #Executable names
COMMON_OBJECTS=FiniteFunctions.o CustomFunctions.o #Objects shared by both executables
LIBS=-I ../../GNUplot/ -lboost_iostreams

#First target in Makefile is default: build both executables, then remove object files
all: ${TARGETS}
	@make clean

TestFiniteFunctions: TestFiniteFunctions.o ${COMMON_OBJECTS} #Make target from objects
	@echo "Linking TestFiniteFunctions..."
	${CC} ${FLAGS} TestFiniteFunctions.o ${COMMON_OBJECTS} ${LIBS} -o TestFiniteFunctions

SampleFunctions: SampleFunctions.o ${COMMON_OBJECTS} #Make target from objects
	@echo "Linking SampleFunctions..."
	${CC} ${FLAGS} SampleFunctions.o ${COMMON_OBJECTS} ${LIBS} -o SampleFunctions

TestFiniteFunctions.o : TestFiniteFunctions.cxx CustomFunctions.h FiniteFunctions.h
	${CC} ${FLAGS} ${LIBS} -c TestFiniteFunctions.cxx

SampleFunctions.o : SampleFunctions.cxx CustomFunctions.h FiniteFunctions.h
	${CC} ${FLAGS} ${LIBS} -c SampleFunctions.cxx

FiniteFunctions.o : FiniteFunctions.cxx FiniteFunctions.h
	${CC} ${FLAGS} ${LIBS} -c FiniteFunctions.cxx

CustomFunctions.o : CustomFunctions.cxx CustomFunctions.h FiniteFunctions.h
	${CC} ${FLAGS} ${LIBS} -c CustomFunctions.cxx

clean: #No targets just run shell command to rm object files and emacs backups
	@rm -f *.o *~

cleantarget: #Delete the executables
	@rm -f ${TARGETS}

.PHONY: all clean cleantarget
