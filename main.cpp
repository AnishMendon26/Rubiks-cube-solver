#include <bits/stdc++.h>
#include "Model/RubiksCube3dArray.cpp"
#include "Solver/DFSSolver.h"
#include "Solver/BFSSolver.h"
#include "Solver/IDDFSSolver.h"
#include "PatternDatabases/CornerDBMaker.h"
#include "Solver/IDAstarSolver.h"

using namespace std;

int main()
{
    // --DFS solver testing----------------------------------------------------------------
    // RubiksCube3dArray cube;
    // cube.print();

    // vector<RubiksCube::MOVE> shuffle_moves = cube.randomShuffleCube(6);
    // for (auto move : shuffle_moves)
    //     cout << cube.getMove(move) << " ";
    // cout << "\n";
    // cube.print();

    // DFSSolver<RubiksCube3dArray, Hash3d> dfsSolver(cube, 8);
    // vector<RubiksCube::MOVE> solve_moves = dfsSolver.solve();

    // for (auto move : solve_moves)
    //     cout << cube.getMove(move) << " ";
    // cout << "\n";
    // dfsSolver.rubiksCube.print();

    // --BFS solver testing-------------------------------------------------------------------
    //    RubiksCube3dArray cube;
    //    cube.print();
    
    //    vector<RubiksCube::MOVE> shuffle_moves = cube.randomShuffleCube(6);
    //    for(auto move: shuffle_moves) cout << cube.getMove(move) << " ";
    //    cout << "\n";
    //    cube.print();
    
    //    BFSSolver<RubiksCube3dArray, Hash3d> bfsSolver(cube);
    //    vector<RubiksCube::MOVE> solve_moves = bfsSolver.solve();
    
    //    for(auto move: solve_moves) cout << cube.getMove(move) << " ";
    //    cout << "\n";
    //    bfsSolver.rubiksCube.print();

    // --IDDFS solver testing-----------------------------------------------------------------
    //    RubiksCube3dArray cube;
    //    cube.print();

    //    vector<RubiksCube::MOVE> shuffle_moves = cube.randomShuffleCube(7);
    //    for (auto move: shuffle_moves) cout << cube.getMove(move) << " ";
    //    cout << "\n";
    //    cube.print();

    //    IDDFSSolver<RubiksCube3dArray, Hash3d> iddfsSolver(cube, 7);
    //    vector<RubiksCube::MOVE> solve_moves = iddfsSolver.solve();

    //    for (auto move: solve_moves) cout << cube.getMove(move) << " ";
    //    cout << "\n";
    //    iddfsSolver.rubiksCube.print();

    // --CornerDBMaker and idastar testing----------------------------------------------------------------
    
    string fileName = "C:\\Users\\anish\\Projects\\Rubiks cube solver\\Databases\\cornerDepth5V1.txt";
    
    // CornerDBMaker dbMaker(fileName, 0x99);
    // dbMaker.bfsAndStore();

    RubiksCube3dArray cube;
    auto shuffleMoves = cube.randomShuffleCube(13);
    cube.print();
    for (auto move: shuffleMoves) cout << cube.getMove(move) << " ";
    cout << "\n";

    IDAstarSolver<RubiksCube3dArray, Hash3d> idaStarSolver(cube, fileName);
    auto moves = idaStarSolver.solve();

    idaStarSolver.rubiksCube.print();
    for (auto move: moves) cout << cube.getMove(move) << " ";
    cout << "\n";

}