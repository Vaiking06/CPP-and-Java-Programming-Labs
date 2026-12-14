#Compile to executable zoo file

#we are using g++ compiler
CC = g++

#make command calls this
all: call

#compiles the main zoo.cpp file and gives an executable zoo file
call: zoo.cpp
	$(CC) -o zoo zoo.cpp

#removes the database 
cleardb: db.txt
	rm db.txt

#first input test case
run1: zoo input1.txt
	./zoo < input1.txt > output1.txt

#second input test case
run2: zoo input2.txt
	./zoo < input2.txt > output2.txt
