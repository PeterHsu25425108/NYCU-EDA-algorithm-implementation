#ifndef FM_SOLVER_H
#define FM_SOLVER_H
#include "DEBUG.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <set>
#include <cmath>
#include <list>
using namespace std;

enum Partition
{
    L = 0,
    R = 1
};

struct Bucket
{
    int max;
    vector<list<int>> nodes;

    Bucket() : max(0) {}

    void reset()
    {
        max = 0;
        for (int i = 0; i < nodes.size(); i++)
        {
            if (!nodes[i].empty())
                nodes[i].clear();
        }
    }

    // input gain, return the reference of the list
    list<int> &operator[](int gain)
    {
        int idx = gain + (nodes.size() / 2);
        return nodes[idx];
    }

    // Copy constructor
    Bucket(const Bucket &bucket)
    {
        this->max = bucket.max;
        // Copy the list, not the pointer
        for (int i = 0; i < bucket.nodes.size(); i++)
        {
            this->nodes[i] = bucket.nodes[i];
        }
    }
};

struct step
{
    int move_node;
    int self_gain;
    int total_gain;
    Partition to_which_part;
};

struct Node
{
    // vector<int> nets_connected;
    int gain;
    Partition part;
    // Whether the node is free or not
    // In the whole process, is free/lock necessary?
    // bool free;

    Node() : gain(0)
    {
        part = R;
    }

    void setPart(bool part)
    {
        if (part)
            this->part = R;
        else
            this->part = L;
    }

    Node(const Node &node)
    {
        // this->nets_connected = node.nets_connected;
        this->gain = node.gain;
        this->part = node.part;
        // this->free = node.free;
    }
};

struct Net
{
    int L_num;
    int R_num;
    // vector<int> nodes_connected;
};

// Implement the Fiduccia-Mattheyses algorithm
class FM_solver
{
    int Pmax;
    const int net_num;
    const int node_num;
    int max, min;
    map<int, vector<int>> node2nets;
    map<int, vector<int>> net2nodes;

    Bucket L_bucket, R_bucket;
    vector<Node> nodes;
    vector<Net> nets;
    int Lpart_num, Rpart_num;
    vector<bool> free;
    bool one_violate;
    // If node_num < 20 and is even, it will turn false if
    // moving the base cell violates the balance constraint
    bool balance_flag;

    // The following variables are used to store the intermediate results
    // for Gk evaluation
    // Duplicate the nodes and nets
    vector<Node> nodes_copy;
    vector<Net> nets_copy;

    // Duplicate Lpart_num and Rpart_num
    int Lpart_num_copy;
    int Rpart_num_copy;

public:
    FM_solver() : net_num(0), node_num(0) {}
    FM_solver(int net_num, int node_num, ifstream &fin);
    void solve();
    void output(ostream &out);
    ~FM_solver() {}

    // Move the base cell to the other partition
    // Apply whaterver update operations are needed
    // Operations include:
    // 1. Update the gain of each node in the nodes_copy
    // 2. Update the bucket list
    // 3. Complement the partition of the base cell
    // 4. Update L_num and R_num of each net in the nets_copy
    void update_gain(int base_cell);

    // Find the base cell with the maximum gain from a given nodes_copy
    int find_base_cell();

    // void move_cell(int base_cell, vector<Node> &nodes_copy, vector<Net> &nets_copy);
    void solver_init();

    void gain_init();
};

// Find the base cell with the maximum gain from a given nodes_copy
// Note that the base cell must be free
// !!: Should balance constraint be considered?
int FM_solver::find_base_cell()
{
    int base_cell = -1;

    if (one_violate)
    {
    }
    else
    {
    }

    return base_cell;
}

// Move the base cell to the other partition
// Apply whaterver update operations are needed
// Operations include:
// 1. Update the gain of each node in the nodes_copy
// 2. Update the bucket list
// 3. Complement the partition of the base cell
// 4. Update L_num and R_num of each net in the nets_copy
// When this function is called, the base cell has not been moved yet
void FM_solver::update_gain(int base_cell)
{

    Partition F = nodes_copy[base_cell].part;
    Partition T = (F == L) ? R : L;

    // Lock the base cell
    free[base_cell] = false;

    // Complement the partition of the base cell
    nodes_copy[base_cell].part = T;

    // Update the gain of each node on nets_copy[net_id]
    // where net_id is a net connected to the base cell
    for (int net_id : node2nets[base_cell])
    {
        // If there is no node in T
        if ((T == L && nets_copy[net_id].R_num == 0) || (T == R && nets_copy[net_id].L_num == 0))
        {
            // increment all free(or Locked too?) cells on nets_copy[net_id]
        }

        // If there is only one node in T
        else if ((T == L && nets_copy[net_id].R_num == 1) || (T == R && nets_copy[net_id].L_num == 1))
        {
            // decrement all free(or Locked too?) cells on nets_copy[net_id]
        }

        // decrement the number of nodes in F on nets_copy[net_id]
        if (F == L)
            nets_copy[net_id].L_num--;
        else
            nets_copy[net_id].R_num--;

        // increment the number of nodes in T on nets_copy[net_id]
        if (T == L)
            nets_copy[net_id].L_num++;
        else
            nets_copy[net_id].R_num++;

        // If there is no node in F
        if ((F == L && nets_copy[net_id].L_num == 0) || (F == R && nets_copy[net_id].R_num == 0))
        {
            // decrement all free(or Locked too?) cells on nets_copy[net_id]
        }
        // If there is only one node in F
        else if ((F == L && nets_copy[net_id].L_num == 1) || (F == R && nets_copy[net_id].R_num == 1))
        {
            // increment all free(or Locked too?) cells on nets_copy[net_id]
        }
    }

    // Update the bucket lists
}

void FM_solver::solve()
{
    // this->solver_init();
    vector<step> steps;

    while (true)
    {
        this->solver_init();

        // if total gain <=0 in all steps, terminate the loop
        bool no_gain = false;
        // Duplicate the nodes and nets
        nodes_copy = nodes;
        nets_copy = nets;

        // Duplicate Lpart_num and Rpart_num
        int Lpart_num_copy = Lpart_num;
        int Rpart_num_copy = Rpart_num;

        int total_gain = 0;

        // Calculate the total gain
        for (int i = 0; i < node_num; i++)
        {

            // Find the base cell with the maximum gain
            int base_cell = find_base_cell();
            int gain = nodes_copy[base_cell].gain;
            Partition to_which_part = (nodes_copy[base_cell].part == L) ? R : L;
            update_gain(base_cell);

            total_gain += gain;
            steps.push_back({base_cell, gain, total_gain, to_which_part});
        }

        // terminate condition

        for (int i = 0; i < steps.size(); i++)
        {
            if (steps[i].total_gain <= 0)
            {
                no_gain = true;
                break;
            }
        }

        if (no_gain)
            break;

        // Initialize the gain of each node for the next iteration
        // Might be unnecessary, if the gain of locked cells are updated
        // gain_init();

        // Update the original nodes and nets;
        // don't need to calculate the gain, it will be calculated in the next iteration
        // don't need to update the bucket list, it will be updated in the next iteration
        for (int i = 0; i < steps.size(); i++)
        {
            // Complement the partition of the base cell in the original nodes
            nodes[steps[i].move_node].part = steps[i].to_which_part;

            // update nets
            for (int net_id : node2nets[steps[i].move_node])
            {
                if (steps[i].to_which_part == L)
                {
                    nets[net_id].L_num++;
                    nets[net_id].R_num--;
                }
                else
                {
                    nets[net_id].L_num--;
                    nets[net_id].R_num++;
                }
            }

            // update Lpart_num and Rpart_num
            if (steps[i].to_which_part == L)
            {
                Lpart_num++;
                Rpart_num--;
            }
            else
            {
                Lpart_num--;
                Rpart_num++;
            }
        }

        // Reset the free array
        for (int i = 0; i < node_num; i++)
        {
            free[i] = true;
        }
    }
}

void FM_solver::gain_init()
{
    for (int i = 0; i < node_num; i++)
    {
        nodes[i].gain = 0;
        if (nodes[i].part == L)
        {
            for (int net_id : node2nets[i])
            {
                if (nets[net_id].R_num == 0)
                    nodes[i].gain--;
                else if (nets[net_id].L_num == 1)
                    nodes[i].gain++;
            }
        }
        else
        {
            for (int net_id : node2nets[i])
            {
                if (nets[net_id].L_num == 0)
                    nodes[i].gain--;
                else if (nets[net_id].R_num == 1)
                    nodes[i].gain++;
            }
        }
    }
}

// Initialize the solver
// Calculate the gain of each node and initialize the bucket list
void FM_solver::solver_init()
{
    // initialize gain of each node
    gain_init();

    // reset bucket lists
    L_bucket.reset();
    // initialize bucket lists
    for (int i = 0; i < node_num; i++)
    {
        if (nodes[i].part == L)
        {
            L_bucket.nodes[nodes[i].gain].push_back(i);
            if (nodes[i].gain > L_bucket.max)
                L_bucket.max = nodes[i].gain;
        }
        else
        {
            R_bucket.nodes[nodes[i].gain].push_back(i);
            if (nodes[i].gain > R_bucket.max)
                R_bucket.max = nodes[i].gain;
        }
    }
}

// constructor
FM_solver::FM_solver(int net_num, int node_num, ifstream &fin) : net_num(net_num), node_num(node_num), nodes(node_num), nets(net_num)
{
    free = vector<bool>(node_num, true);
    this->Pmax = 0;

    double raw_max = 0.55 * node_num;
    double raw_min = 0.45 * node_num;
    // The smallest upper bound for the number of nodes in one partition
    int ub = (int)raw_max;
    // int lb = (int)raw_min + 1;

    one_violate = false;
    balance_flag = true;

    if (node_num < 20)
    {
        if (node_num % 2 == 0)
        {
            one_violate = true;
            min = node_num / 2 - 1;
            max = node_num / 2 + 1;
        }
        else
        {
            min = node_num / 2;
            max = node_num / 2 + 1;
        }
    }
    else
    {
        min = ceil(0.45 * node_num);
        max = floor(0.55 * node_num);
    }

    // Assign the first max nodes to partition L and the rest to partition R
    for (int i = 0; i < node_num; i++)
    {
        if (i < max)
        {
            nodes[i].setPart(L);
        }
    }
    Lpart_num = max;
    Rpart_num = node_num - max;

    for (int i = 0; i < net_num; i++)
    {
        int node_id;
        fin >> node_id;

        // update node2net and net2node
        node2nets[node_id].push_back(i);
        net2nodes[i].push_back(node_id);

        // update net's L_num and R_num
        if (nodes[node_id].part == L)
            nets[i].L_num++;
        else
            nets[i].R_num++;

        // update Pmax
        // def of Pmax: maximum number of pins on a node
        if (node2nets[node_id].size() > Pmax)
            Pmax = node2nets[node_id].size();
    }

    // initialize bucket list
    L_bucket.nodes.resize(Pmax + 1);
    R_bucket.nodes.resize(Pmax + 1);
}

// output the result to output.txt
void FM_solver::output(ostream &out)
{
    if (DEBUG)
    {
        out << "Partition of nodes:" << endl;
    }
    for (int i = 0; i < nodes.size(); i++)
    {
        if (DEBUG)
        {
            out << "Node[" << i << "]" << endl;
        }
        out << nodes[i].part << endl;
    }
}

#endif