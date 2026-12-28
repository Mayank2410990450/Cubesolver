#include <iostream>
#include <chrono>
#include <string>
#include <vector>

#include "Model/RubiksCube3dArray.h"
#include "Model/RubiksCube1dArray.h"
#include "Model/RubiksCubeBitboard.h"
#include "Solver/DFSSolver.h"
#include "Solver/BFSSolver.h"
#include "Solver/IDDFSSolver.h"
#include "Solver/IDAstarSolver.h"
#include "PatternDatabases/CornerDBMaker.h"

using namespace std;

static void printMoves(const vector<RubiksCube::MOVE> &moves) {
    for (auto m : moves) {
        cout << RubiksCube::getMove(m) << " ";
    }
    cout << "\n";
}

int main(int argc, char *argv[]) {
    const string dbPath = "cornerDepth5V1.txt";
    bool generateDB = false;
    bool runIDAStar = false;

    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--generate-db") generateDB = true;
        if (arg == "--idastar") runIDAStar = true;
    }

    if (generateDB) {
        cout << "Generating Corner Pattern Database at " << dbPath << " (init depth = 0x99)...\n";
        auto t0 = chrono::high_resolution_clock::now();
        CornerDBMaker dbMaker(dbPath, 0x99);
        dbMaker.bfsAndStore(8);
        auto t1 = chrono::high_resolution_clock::now();
        double secs = chrono::duration<double>(t1 - t0).count();
        cout << "Corner PDB generated in " << secs << " seconds.\n";
    }

    // 1. DFS Solver (3D Array representation)
    {
        cout << "=== DFS Solver (5-move scramble, 3D Array) ===\n";
        RubiksCube3dArray cube;
        auto shuffleMoves = cube.randomShuffleCube(5);
        cout << "Scramble: ";
        printMoves(shuffleMoves);

        auto t0 = chrono::high_resolution_clock::now();
        DFSSolver<RubiksCube3dArray, Hash3d> dfsSolver(cube, 6);
        auto solution = dfsSolver.solve();
        auto t1 = chrono::high_resolution_clock::now();

        cout << "Solution (" << solution.size() << " moves): ";
        printMoves(solution);
        cout << "Solved: " << (dfsSolver.rubiksCube.isSolved() ? "YES" : "NO")
             << " | Time: " << chrono::duration<double>(t1 - t0).count() << "s\n\n";
    }

    // 2. BFS Solver (1D Array representation)
    {
        cout << "=== BFS Solver (5-move scramble, 1D Array) ===\n";
        RubiksCube1dArray cube;
        auto shuffleMoves = cube.randomShuffleCube(5);
        cout << "Scramble: ";
        printMoves(shuffleMoves);

        auto t0 = chrono::high_resolution_clock::now();
        BFSSolver<RubiksCube1dArray, Hash1d> bfsSolver(cube);
        auto solution = bfsSolver.solve();
        auto t1 = chrono::high_resolution_clock::now();

        cout << "Solution (" << solution.size() << " moves): ";
        printMoves(solution);
        cout << "Solved: " << (bfsSolver.rubiksCube.isSolved() ? "YES" : "NO")
             << " | Time: " << chrono::duration<double>(t1 - t0).count() << "s\n\n";
    }

    // 3. IDDFS Solver (Bitboard representation)
    {
        cout << "=== IDDFS Solver (6-move scramble, Bitboard) ===\n";
        RubiksCubeBitboard cube;
        auto shuffleMoves = cube.randomShuffleCube(6);
        cout << "Scramble: ";
        printMoves(shuffleMoves);

        auto t0 = chrono::high_resolution_clock::now();
        IDDFSSolver<RubiksCubeBitboard, HashBitboard> iddfsSolver(cube, 7);
        auto solution = iddfsSolver.solve();
        auto t1 = chrono::high_resolution_clock::now();

        cout << "Solution (" << solution.size() << " moves): ";
        printMoves(solution);
        cout << "Solved: " << (iddfsSolver.rubiksCube.isSolved() ? "YES" : "NO")
             << " | Time: " << chrono::duration<double>(t1 - t0).count() << "s\n\n";
    }

    // 4. Korf's IDA* Solver (Bitboard + Corner Pattern Database)
    if (runIDAStar) {
        cout << "=== Korf's IDA* Solver (13-move scramble, Bitboard + Corner PDB) ===\n";
        RubiksCubeBitboard cube;
        auto shuffleMoves = cube.randomShuffleCube(13);
        cout << "Scramble: ";
        printMoves(shuffleMoves);
        cube.print();

        auto t0 = chrono::high_resolution_clock::now();
        IDAstarSolver<RubiksCubeBitboard, HashBitboard> idAstarSolver(cube, dbPath);
        auto solution = idAstarSolver.solve();
        auto t1 = chrono::high_resolution_clock::now();

        cout << "Solution (" << solution.size() << " moves): ";
        printMoves(solution);
        cout << "Solved: " << (idAstarSolver.rubiksCube.isSolved() ? "YES" : "NO")
             << " | Time: " << chrono::duration<double>(t1 - t0).count() << "s\n";
    } else {
        cout << "Tip: Run with --generate-db to build the corner pattern database, "
                "then --idastar to run Korf's IDA* on a 13-move scramble.\n";
    }

    return 0;
}
