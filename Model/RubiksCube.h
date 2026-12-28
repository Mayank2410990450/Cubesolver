#ifndef RUBIKS_CUBE_SOLVER_RUBIKSCUBE_H
#define RUBIKS_CUBE_SOLVER_RUBIKSCUBE_H

#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>

using namespace std;

/**
 * Abstract base class representing a 3x3x3 Rubik's Cube.
 * Defines the standard face, color, and move enums, corner inspection helpers,
 * printing, scrambling, and pure virtual move/query methods implemented by
 * concrete cube representations (3D array, 1D array, and 64-bit bitboard).
 */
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
        YELLOW
    };

    enum class MOVE {
        L, LPRIME, L2,
        R, RPRIME, R2,
        U, UPRIME, U2,
        D, DPRIME, D2,
        F, FPRIME, F2,
        B, BPRIME, B2
    };

    /*
     * Returns the color of the cell at (row, col) on the given face.
     * For each face, looking directly at it:
     *   rows are indexed top-to-bottom (0..2)
     *   cols are indexed left-to-right (0..2)
     */
    virtual COLOR getColor(FACE face, unsigned row, unsigned col) const = 0;

    static char getColorLetter(COLOR color);

    virtual bool isSolved() const = 0;

    static string getMove(MOVE ind);

    /*
     * Prints the Rubik's Cube in a planar net layout:
     *       U
     *     L F R B
     *       D
     */
    void print() const;

    /*
     * Applies `times` random moves to the cube and returns the move sequence.
     */
    vector<MOVE> randomShuffleCube(unsigned int times);

    RubiksCube &move(MOVE ind);
    RubiksCube &invert(MOVE ind);

    /*
     * Rotational moves on the 3x3x3 Rubik's Cube.
     */
    virtual RubiksCube &f() = 0;
    virtual RubiksCube &fPrime() = 0;
    virtual RubiksCube &f2() = 0;

    virtual RubiksCube &u() = 0;
    virtual RubiksCube &uPrime() = 0;
    virtual RubiksCube &u2() = 0;

    virtual RubiksCube &l() = 0;
    virtual RubiksCube &lPrime() = 0;
    virtual RubiksCube &l2() = 0;

    virtual RubiksCube &r() = 0;
    virtual RubiksCube &rPrime() = 0;
    virtual RubiksCube &r2() = 0;

    virtual RubiksCube &d() = 0;
    virtual RubiksCube &dPrime() = 0;
    virtual RubiksCube &d2() = 0;

    virtual RubiksCube &b() = 0;
    virtual RubiksCube &bPrime() = 0;
    virtual RubiksCube &b2() = 0;

    string getCornerColorString(uint8_t ind) const;
    uint8_t getCornerIndex(uint8_t ind) const;
    uint8_t getCornerOrientation(uint8_t ind) const;

    virtual ~RubiksCube() = default;
};

#endif // RUBIKS_CUBE_SOLVER_RUBIKSCUBE_H
