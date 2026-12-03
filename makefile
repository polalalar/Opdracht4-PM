# eenvoudige makefile
all: hoofd.o gobord.o
	g++ -Wall -Wextra -o run gobord.o hoofd.o
gobord.o: gobord.cpp gobord.h
	g++ -Wall -Wextra -c gobord.cpp
hoofd.o: hoofd.cpp gobord.h
	g++ -Wall -Wextra -c hoofd.cpp
