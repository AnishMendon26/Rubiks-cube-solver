SRC = main.cpp Model/RubiksCube.cpp \
      PatternDatabases/CornerDBMaker.cpp \
      PatternDatabases/CornerPatternDatabase.cpp \
      PatternDatabases/PatternDatabase.cpp \
      PatternDatabases/NibbleArray.cpp \
      PatternDatabases/math.cpp

start:
	g++ -Wall -O3 $(SRC) -o main.exe
	.\main.exe