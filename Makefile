SRC = main.cpp Model/RubiksCube.cpp

start:
	g++ -Wall $(SRC) -o main.exe
	.\main.exe