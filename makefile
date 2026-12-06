# eenvoudige makefile
all: hoofd.o gobord.o stapel.o
	g++ -Wall -Wextra -o run gobord.o hoofd.o stapel.o
gobord.o: gobord.cpp gobord.h stapel.h
	g++ -Wall -Wextra -c gobord.cpp
hoofd.o: hoofd.cpp gobord.h stapel.h
	g++ -Wall -Wextra -c hoofd.cpp
stapel.o: stapel.cpp stapel.h
	g++ -Wall -Wextra -c stapel.cpp