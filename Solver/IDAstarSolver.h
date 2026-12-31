#include<bits/stdc++.h>
#include "../Model/RubiksCube.h"

#ifndef RUBIKS_CUBE_SOLVER_IDASTARSOLVER_H
#define RUBIKS_CUBE_SOLVER_IDASTARSOLVER_H

template<typename T, typename H>
class IDAstarSolver {
    private:
        CornerPatternDatabase cornerDB;
        vector<RubiksCube::MOVE> moves;

        bool dfs(int depth, int bound, int lastFace, int &nextBound) {
            int f = depth + (int) cornerDB.getNumMoves(rubiksCube);
            if (f > bound) {
                nextBound = min(nextBound, f);
                return false;
            }
            if (rubiksCube.isSolved()) return true;

            for (int i = 0; i < 18; i++) {
                int face = i / 3;
                if (lastFace != -1) {
                    // don't turn the same face twice in a row
                    if (face == lastFace) continue;
                    // opposite faces commute, so try only one order
                    if (face / 2 == lastFace / 2 && face < lastFace) continue;
                }

                auto move = RubiksCube::MOVE(i);
                rubiksCube.move(move);
                moves.push_back(move);

                if (dfs(depth + 1, bound, face, nextBound)) return true;

                moves.pop_back();
                rubiksCube.invert(move);
            }
            return false;
        }

    public:
        T rubiksCube;

        IDAstarSolver(T _rubiksCube, string fileName) {
            rubiksCube = _rubiksCube;
            cornerDB.fromFile(fileName);
        }

        vector<RubiksCube::MOVE> solve() {
            moves.clear();
            int bound = cornerDB.getNumMoves(rubiksCube);

            while (bound <= 20) {
                cout << "Searching depth " << bound << "..." << endl;
                int nextBound = 100;
                if (dfs(0, bound, -1, nextBound)) return moves;
                bound = nextBound;
            }
            cout << "No solution found. Check the scanned cube." << endl;
            return moves;
        }
};

#endif