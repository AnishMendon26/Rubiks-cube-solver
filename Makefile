SRC = main.cpp Model/RubiksCube.cpp \
      PatternDatabases/CornerDBMaker.cpp \
      PatternDatabases/CornerPatternDatabase.cpp \
      PatternDatabases/PatternDatabase.cpp \
      PatternDatabases/NibbleArray.cpp \
      PatternDatabases/math.cpp \
      Scanner/CubeScanner.cpp

OPENCV = $(shell pkg-config --cflags --libs opencv5)

start:
	g++ -Wall -O3 -I. $(SRC) -o main.exe $(OPENCV)
	.\main.exe