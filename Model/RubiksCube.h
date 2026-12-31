#include "bits/stdc++.h"

#ifndef RUBIKS_CUBE_SOLVER_RUBIKSCUBE_H
#define RUBIKS_CUBE_SOLVER_RUBIKSCUBE_H

using namespace std;

class RubiksCube {
    public:
        enum class FACE {
            UP,
            LEFT,
            FRONT,
            RIGHT,
            BACK,
            DOWN
        };

        enum class COLOR {
            WHITE,
            GREEN,
            RED,
            BLUE,
            ORANGE,
            YELLOW,
            UNKNOWN
        };

        enum class MOVE {
            L, LPRIME, L2,
            R, RPRIME, R2,
            D, DPRIME, D2,
            U, UPRIME, U2,
            F, FPRIME, F2,
            B, BPRIME, B2
        };

        // gets color of the cell at (row, col) in face.
        virtual COLOR getColor(FACE face, unsigned row, unsigned col) const = 0;

        // returns the first letter of the color (used for printing)
        static char getColorLetter(COLOR color);

        // returns the move in string format
        static string getMove(MOVE ind);

        // returns if the rubiks cube is solved or not.
        virtual bool isSolved() const = 0;

        //prints rubiks cube in planar representation.
        void print() const;

        //shuffles the cube randomly for 'times' times.
        vector<MOVE> randomShuffleCube(unsigned int times);

        //performs move on rubiks cube
        RubiksCube &move(MOVE ind);

        //inverts a move
        RubiksCube &invert(MOVE ind);

        //rotational moves

        virtual RubiksCube &f() = 0;

        virtual RubiksCube &fPrime() = 0;

        virtual RubiksCube &f2() = 0;

        virtual RubiksCube &b() = 0;

        virtual RubiksCube &bPrime() = 0;

        virtual RubiksCube &b2() = 0;

        virtual RubiksCube &u() = 0;

        virtual RubiksCube &uPrime() = 0;

        virtual RubiksCube &u2() = 0;

        virtual RubiksCube &d() = 0;

        virtual RubiksCube &dPrime() = 0;

        virtual RubiksCube &d2() = 0;

        virtual RubiksCube &l() = 0;

        virtual RubiksCube &lPrime() = 0;

        virtual RubiksCube &l2() = 0;

        virtual RubiksCube &r() = 0;

        virtual RubiksCube &rPrime() = 0;

        virtual RubiksCube &r2() = 0;

        string getCornerColorString(uint8_t ind) const;

        uint8_t getCornerIndex(uint8_t ind) const;

        uint8_t getCornerOrientation(uint8_t ind) const;

        virtual void setColor(FACE face, int row, int col, COLOR color) = 0;
};

#endif