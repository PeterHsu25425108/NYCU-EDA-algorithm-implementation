#include <stdio.h>
#include <iostream>
#include "cudd.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <limits.h>

#define DEBUG 0

using namespace std;

void parse(ifstream &in_file, vector<string> &products, vector<string> &orders);
void buildOrderMap(vector<string> &orders, map<char, int> order_maps[]);
void buildROBDD(string input_file, string order, map<char, int> order_map, vector<string> products, int num_var, int &min_num, ofstream &out_file);

void write_dd(DdNode *dd, const char *filename, DdManager *gbm);

int main(int argc, char **argv)
{
    string input_file = argv[1];
    string output_file = argv[2];

    ifstream in_file(input_file);
    ofstream out_file(output_file);

    int min_num = INT_MAX;
    vector<string> products;
    vector<string> orders;
    int num_var;
    int num_orders;

    parse(in_file, products, orders);
    num_var = orders[0].size();
    num_orders = orders.size();

    map<char, int> order_maps[num_orders];
    buildOrderMap(orders, order_maps);

    for (int i = 0; i < num_orders; i++)
    {
        buildROBDD(input_file, orders[i], order_maps[i], products, num_var, min_num, out_file);
    }

    out_file << min_num << endl;

    in_file.close();
    out_file.close();

    return 0;
}

void buildROBDD(string input_file, string order, map<char, int> order_map, vector<string> products, int num_var, int &min_num, ofstream &out_file)
{
    DdManager *gbm;
    gbm = Cudd_Init(0, 0, CUDD_UNIQUE_SLOTS, CUDD_CACHE_SLOTS, 0);
    DdNode *bdd, *tmp; // the root of the ROBDD
    bdd = Cudd_ReadLogicZero(gbm);
    Cudd_Ref(bdd);

    // debug
    string record = "";
    //

    for (int i = 0; i < products.size(); i++)
    {
        // build up the product using tmp
        tmp = Cudd_ReadOne(gbm);
        Cudd_Ref(tmp);

        for (int j = 0; j < products[i].length(); j++)
        {
            char var_char = products[i][j];
            bool neg = isupper(var_char);

            // debug
            if (DEBUG)
            {
                cout << "var: " << var_char << endl;
                record += var_char;
            }

            if (neg)
            {
                var_char = tolower(var_char);
            }

            DdNode *var = Cudd_bddIthVar(gbm, order_map[var_char]);
            Cudd_Ref(var);

            if (neg)
            {
                var = Cudd_Not(var);
            }

            tmp = Cudd_bddAnd(gbm, tmp, var);
            Cudd_Ref(tmp);

            Cudd_RecursiveDeref(gbm, var);
        }

        // add tmp to the bdd
        bdd = Cudd_bddOr(gbm, bdd, tmp);
        Cudd_Ref(bdd);

        // debug
        if (DEBUG)
        {
            record += " + ";
        }

        Cudd_RecursiveDeref(gbm, tmp);
    }

    // produce the add based on the bdd
    DdNode *add = Cudd_BddToAdd(gbm, bdd);

    if (DEBUG)
    {
        Cudd_PrintDebug(gbm, bdd, num_var, 3);
        cout << "@ dagsize: " << Cudd_DagSize(add) << endl; // the final output
    }

    min_num = min(min_num, Cudd_DagSize(add));

    // write the add to a dot file
    string filename = input_file;
    filename = filename.substr(0, filename.size() - 4);
    filename = filename + "_" + order + ".dot";
    if (DEBUG)
    {
        cout << "filename: " << filename << endl;
    }
    // filename = "special_case4.dot";
    write_dd(add, filename.c_str(), gbm);

    Cudd_RecursiveDeref(gbm, bdd);
    Cudd_RecursiveDeref(gbm, add);
    Cudd_Quit(gbm);

    // debug
    if (DEBUG)
    {
        cout << "Record: " << record << endl;
    }
}

void buildOrderMap(vector<string> &orders, map<char, int> order_maps[])
{
    for (int i = 0; i < orders.size(); i++)
    {
        for (int j = 0; j < orders[i].size(); j++)
        {
            order_maps[i][orders[i][j]] = j;
        }
    }

    if (DEBUG)
    {
        for (int i = 0; i < orders.size(); i++)
        {
            cout << "Order " << i << ": " << endl;
            for (auto it = order_maps[i].begin(); it != order_maps[i].end(); it++)
            {
                cout << it->first << " " << it->second << endl;
            }
        }
    }
}

void parse(ifstream &in_file, vector<string> &products, vector<string> &orders)
{
    string func_str;
    getline(in_file, func_str);
    stringstream ss_func(func_str.substr(0, func_str.size() - 1));

    if (DEBUG)
    {
        cout << "Function: " << func_str << endl;
    }

    string temp;
    while (getline(ss_func, temp, '+'))
    {
        if (DEBUG)
        {
            cout << "product: " << temp << endl;
        }
        products.push_back(temp);
    }

    string order_str;
    int count = 0;
    while (getline(in_file, order_str))
    {
        orders.push_back(order_str.substr(0, order_str.size() - 1));
    }

    if (DEBUG)
    {
        cout << "Orders: " << endl;
        for (int i = 0; i < orders.size(); i++)
        {
            cout << "* " << orders[i] << endl;
        }
    }
}

void write_dd(DdNode *dd, const char *filename, DdManager *gbm)
{
    FILE *outfile;
    outfile = fopen(filename, "w");
    DdNode **ddnodearray = (DdNode **)malloc(sizeof(DdNode *));
    ddnodearray[0] = dd;
    Cudd_DumpDot(gbm, 1, ddnodearray, NULL, NULL, outfile);
    free(ddnodearray);
    fclose(outfile);
}