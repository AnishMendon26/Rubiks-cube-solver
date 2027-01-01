FROM gcc:14
WORKDIR /app
COPY . .
RUN g++ -std=c++17 -O3 -I. -pthread server.cpp Model/RubiksCube.cpp \
    PatternDatabases/CornerPatternDatabase.cpp PatternDatabases/PatternDatabase.cpp \
    PatternDatabases/NibbleArray.cpp PatternDatabases/math.cpp -o server
CMD ["./server"]