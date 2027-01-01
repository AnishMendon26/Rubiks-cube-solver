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

.PHONY: web

web:
	g++ -std=c++17 -O3 -I. -D_WIN32_WINNT=0x0A00 server.cpp $(filter-out main.cpp,$(SRC)) -o server.exe $(OPENCV) -lws2_32
	./server.exe