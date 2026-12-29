#include <bits/stdc++.h>
#include "Model/RubiksCube3dArray.cpp"
using namespace std;

int main() {
    RubiksCube3dArray obj;
    obj.print();
    obj.randomShuffleCube(4);
    obj.print();
}