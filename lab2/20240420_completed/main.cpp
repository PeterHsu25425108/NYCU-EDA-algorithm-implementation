#include <iostream>
#include <fstream>
#include "FM_solver.h"
//  Determine whether to print the debug messages
#include "DEBUG.h"
#include <cmath>
using namespace std;

// input format:
// net_num node_num

int main(int argc, char *argv[])
{
    string input_file = argv[1];
    ifstream fin(input_file);
    ofstream fout("output.txt");
    // read net_num and node_num
    int net_num, node_num;
    fin >> net_num >> node_num;

    FM_solver solver(net_num, node_num, fin);

    if (DEBUG)
    {
        cout << "Solver created\n";
    }

    solver.solve();

    if (DEBUG)
    {
        cout << "Solver solved\n";
    }

    solver.output(fout);

    if (DEBUG)
    {
        cout << "Solver output\n";
    }

    fin.close();
    fout.close();

    return 0;
}