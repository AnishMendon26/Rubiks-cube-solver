#include "httplib.h"
#include <bits/stdc++.h>
#include "PatternDatabases/CornerPatternDatabase.h"
#include "Model/RubiksCube3dArray.cpp"
#include "Solver/IDAstarSolver.h"


using namespace std;

int main() {
    httplib::Server app;
    app.set_mount_point("/", "./web");

    app.Get("/solve", [](const httplib::Request &req, httplib::Response &res) {
        RubiksCube3dArray cube;
        istringstream in(req.get_param_value("scramble"));
        string name;
        while (in >> name) {
            bool found = false;
            for (int i = 0; i < 18 && !found; i++)
                if (cube.getMove(RubiksCube::MOVE(i)) == name) {
                    cube.move(RubiksCube::MOVE(i));
                    found = true;
                }
            if (!found) { res.set_content("Unknown move: " + name, "text/plain"); return; }
        }

        IDAstarSolver<RubiksCube3dArray, Hash3d> solver(cube, "Databases/cornerDepth5V1.txt");
        string out;
        for (auto m : solver.solve()) out += cube.getMove(m) + " ";
        res.set_content(out.empty() ? "Already solved" : out, "text/plain");
    });

    app.Get("/solvestate", [](const httplib::Request &req, httplib::Response &res) {
        string s = req.get_param_value("state");
        map<char, RubiksCube::COLOR> colors = {
            {'W', RubiksCube::COLOR::WHITE},  {'R', RubiksCube::COLOR::RED},
            {'O', RubiksCube::COLOR::ORANGE}, {'Y', RubiksCube::COLOR::YELLOW},
            {'G', RubiksCube::COLOR::GREEN},  {'B', RubiksCube::COLOR::BLUE}};
        if (s.size() != 54 || s.find_first_not_of("WROYGB") != string::npos) {
            res.set_content("Invalid cube state", "text/plain");
            return;
        }

        RubiksCube3dArray cube;
        for (int f = 0; f < 6; f++)
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    cube.setColor(RubiksCube::FACE(f), i, j, colors[s[f * 9 + i * 3 + j]]);

        IDAstarSolver<RubiksCube3dArray, Hash3d> solver(cube, "Databases/cornerDepth5V1.txt");
        string out;
        for (auto m : solver.solve()) out += cube.getMove(m) + " ";
        res.set_content(!out.empty() ? out : cube.isSolved() ? "Already solved" : "No solution found", "text/plain");
    });

    const char *p = getenv("PORT");
    int port = p ? stoi(p) : 8080;
    cout << "Server running on port " << port << endl;
    app.listen("0.0.0.0", port);
}