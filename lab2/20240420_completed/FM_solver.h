#ifndef FM_SOLVER_H
#define FM_SOLVER_H
#include "DEBUG.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <set>
#include <cmath>
#include <list>
#include <climits>
#include <algorithm>
using namespace std;

enum Partition
{
    L = 0,
    R = 1
};

struct Bucket
{
    // the idx in nodes where the max gain is
    int max_idx;
    bool empty;
    vector<list<int>> nodes;
    // store the iterator pointing to the node in the bucket
    vector<list<int>::iterator> node_iter;
    // if node_iter[i] is empty, then node_iter[i] = null_list.end()
    list<int> null_list;

    Bucket() : max_idx(-1), empty(true)
    {
        ;
    }

    Bucket(int node_num) : max_idx(-1), empty(true), node_iter(node_num, null_list.end())
    {
        ;
    }

    // function for debugging
    /*
        bool cell_in_bucket(int node_id)
        {
            list<int>::iterator it;
            it = node_iter[node_id];

            if (empty)
            {
                cout << "bucket is empty when cell_in_bucket called\n";
                return false;
            }

            if (it == null_list.end())
                return false;
            else
                return true;
        }

        bool cell_with_such_gain(int node_id, int gain)
        {
            list<int>::iterator it;
            it = node_iter[node_id];

            if (empty)
            {
                cout << "bucket is empty when cell_with_such_gain called\n";
                return false;
            }

            if (it == null_list.end())
                return false;
            else
            {
                int gain_of_node = gain_of_cell(node_id);
                return gain_of_node == gain;
            }
        }

        int gain_of_cell(int node_id)
        {
            list<int>::iterator it;
            it = node_iter[node_id];

            if (empty)
            {
                cout << "bucket is empty when gain_of_cell called\n";
                return -1;
            }

            if (it == null_list.end())
            {
                cout << "cell not in the bucket\n";
                return -1;
            }

            for (int i = 0; i < nodes.size(); i++)
            {
                if (find(nodes[i].begin(), nodes[i].end(), node_id) != nodes[i].end())
                {
                    int gain = i - (nodes.size() / 2);
                    return gain;
                }
            }
            return INT_MIN;
        }

        bool isMax(int node_id)
        {
            if (empty)
            {
                cout << "bucket is empty when isMax called\n";
                return false;
            }

            int gain = gain_of_cell(node_id);
            return gain == getMaxGain();
        }*/

    /*-------------------------*/

    int getMaxGain() const
    {
        if (empty)
            return INT_MIN;
        return max_idx - (nodes.size() / 2);
    }

    bool isEmpty() const
    {
        return empty;
    }

    // return the max gain node
    int findMaxCell()
    {
        if (empty)
        {
            return -1;
        }

        if (nodes[max_idx].empty())
        {
            cout << "!!!: nodes[max] is empty" << endl;
            cout << "max = " << getMaxGain() << " nodes.size() = " << nodes.size() << endl;
        }
        return nodes[max_idx].front();
    }

    void reset()
    {
        max_idx = -1;
        for (int i = 0; i < nodes.size(); i++)
        {
            if (!nodes[i].empty())
                nodes[i].clear();
        }

        for (int i = 0; i < node_iter.size(); i++)
        {
            node_iter[i] = null_list.end();
        }

        empty = true;
    }

    // input gain, return the reference of the list
    /*list<int> &operator[](int gain)
    {

        int idx = gain + (nodes.size() / 2);

        if (empty || nodes[idx].empty())
        {
            cout << "!!!: nodes[idx] is empty" << endl;
            cout << (*this) << endl;
            return nodes[idx];
        }

        return nodes[idx];
    }*/

    // operator<<
    friend ostream &operator<<(ostream &out, const Bucket &bucket)
    {
        out << "empty: " << bucket.empty << endl;
        out << "max_idx: " << bucket.max_idx << endl;
        out << "max gain = " << bucket.getMaxGain() << endl;
        for (int i = 0; i < bucket.nodes.size(); i++)
        {
            if (!bucket.nodes[i].empty())
            {
                int size = bucket.nodes.size();
                out << "nodes of gain " << i - (size / 2) << ": ";
                /*out << "nodes.size(): " << bucket.nodes.size() << endl;
                out << "gain = " << i - (bucket.nodes.size() / 2) << ": ";*/
                for (int node : bucket.nodes[i])
                {
                    out << node << " ";
                }
                out << endl;
            }
            else
            {
                int gain = i - (bucket.nodes.size() / 2);
                out << "nodes of gain " << gain << " is empty" << endl;
            }
        }

        for (int i = 0; i < bucket.node_iter.size(); i++)
        {
            if (bucket.node_iter[i] != bucket.null_list.end())
            {
                out << "node_iter[" << i << "]->" << *(bucket.node_iter[i]) << endl;
            }
        }

        return out;
    }

    void remove(int node_id, int gain)
    {
        if (empty)
        {
            cout << "!!!: remove from empty bucket" << endl;
            return;
        }
        else if (nodes[gain + (nodes.size() / 2)].empty())
        {
            cout << "!!!: remove from empty list" << endl;
            return;
        }
        // if node is not in the list
        else if (node_iter[node_id] == null_list.end())
        {
            cout << "!!!: node not in the list" << endl;
            return;
        }

        nodes[gain + (nodes.size() / 2)].erase(node_iter[node_id]);
        node_iter[node_id] = null_list.end();
        if (nodes[gain + (nodes.size() / 2)].empty() && gain == getMaxGain())
        {
            max_idx--;
            while (max_idx >= 0 && nodes[max_idx].empty())
            {
                max_idx--;
            }

            if (max_idx < 0)
                empty = true;
        }
    }

    void insert(int node_id, int gain)
    {
        // cout << "insert node: " << node_id << " gain: " << gain << endl;
        nodes[gain + (nodes.size() / 2)].push_back(node_id);
        // cout << "node pushed: " << node_id << " gain: " << gain << endl;
        node_iter[node_id] = --nodes[gain + (nodes.size() / 2)].end();
        // cout << "node_iter[" << node_id << "] = " << *node_iter[node_id] << endl;
        if (gain > getMaxGain())
            max_idx = gain + (nodes.size() / 2);
        if (empty)
            empty = false;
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

    // operator<<
    friend ostream &operator<<(ostream &out, const Node &node)
    {
        out << "gain: " << node.gain << " part: " << (node.part == L ? "L" : "R");
        return out;
    }
};

struct Net
{
    int L_num;
    int R_num;
    // vector<int> nodes_connected;
    friend ostream &operator<<(ostream &out, const Net &net)
    {
        out << "L_num: " << net.L_num << " R_num: " << net.R_num;
        return out;
    }
};

// Implement the Fiduccia-Mattheyses algorithm
class FM_solver
{
    int Pmax;
    const int net_num;
    const int node_num;
    int max, min;
    vector<vector<int>> node2nets;
    vector<vector<int>> net2nodes;

    Bucket L_bucket, R_bucket;
    vector<Node> nodes;
    vector<Net> nets;
    int Lpart_num, Rpart_num;
    vector<bool> free;
    // bool one_violate;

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
    // void update_bucket(int base_cell);

    // Find the base cell with the maximum gain from a given nodes_copy
    int find_base_cell();

    // void move_cell(int base_cell, vector<Node> &nodes_copy, vector<Net> &nets_copy);
    void solver_init();

    void bucklist_reset();

    void gain_init();

    int cut_size(bool copy);
};

// Find the base cell with the maximum gain from a given nodes_copy
// Note that the base cell must be free
// !!: Should balance constraint be considered?
int FM_solver::find_base_cell()
{
    int base_cell = -1;

    if (L_bucket.isEmpty() && R_bucket.isEmpty())
    {
        cout << "Both buckets are empty\n";
        return -1;
    }

    // case where L_bucket or R_bucket is empty
    if (L_bucket.isEmpty() && !R_bucket.isEmpty())
    {
        base_cell = R_bucket.findMaxCell();
        return base_cell;
    }
    else if (!L_bucket.isEmpty() && R_bucket.isEmpty())
    {
        base_cell = L_bucket.findMaxCell();
        return base_cell;
    }
    else if (L_bucket.isEmpty() && R_bucket.isEmpty())
    {
        cout << "**: Enter both empty in find_base_cell\n";
        return -1;
    }

    if (L_bucket.getMaxGain() > R_bucket.getMaxGain())
    {
        // Move
        if (Rpart_num_copy >= max || Lpart_num_copy <= min)
        {
            base_cell = R_bucket.findMaxCell();
        }
        else
        {
            base_cell = L_bucket.findMaxCell();
            if (base_cell == -1)
            {
                base_cell = R_bucket.findMaxCell();
            }
        }
    }
    else if (R_bucket.getMaxGain() > L_bucket.getMaxGain())
    {
        if (DEBUG)
        {
            cout << "R_bucket.max > L_bucket.max" << endl;
            cout << "Lpart_num_copy: " << Lpart_num_copy << " Rpart_num_copy: " << Rpart_num_copy << endl;
        }

        if (Lpart_num_copy >= max || Rpart_num_copy <= min)
        {
            base_cell = L_bucket.findMaxCell();
        }
        else
        {
            base_cell = R_bucket.findMaxCell();
            if (base_cell == -1)
            {
                base_cell = L_bucket.findMaxCell();
            }
        }
    }
    else // L_bucket.max == R_bucket.max
    {
        /*if (DEBUG)
        {
            cout << "L_bucket.max == R_bucket.max" << endl;
        }*/

        if (Lpart_num_copy > Rpart_num_copy)
        {
            base_cell = L_bucket.findMaxCell();
            if (base_cell == -1)
            {
                base_cell = R_bucket.findMaxCell();
            }
        }
        else
        {
            base_cell = R_bucket.findMaxCell();
            if (base_cell == -1)
            {
                base_cell = L_bucket.findMaxCell();
            }
        }
    }
    //}

    if (DEBUG)
    {
        cout << "base_cell: " << base_cell << endl;
    }

    /*if (base_cell == 35856)
    {
        if (nodes_copy[base_cell].part == L)
        {
            cout << "L_bucket: " << endl;
            cout << L_bucket << endl;
        }
        else
        {
            cout << "R_bucket: " << endl;
            cout << R_bucket << endl;
        }
    }*/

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
    /*if (base_cell == 70210)
    {
        cout << "Update gain\n";
        cout << "free[base_cell] = " << free[base_cell] << endl;
    }*/

    if (DEBUG)
    {
        cout << "Update gain\n";
    }

    Partition F = nodes_copy[base_cell].part;
    Partition T = (F == L) ? R : L;

    // cout << "F block = " << (F == L ? "L" : "R") << " T block = " << (T == L ? "L" : "R") << endl;

    // Lock the base cell
    free[base_cell] = false;

    // Complement the partition of the base cell
    nodes_copy[base_cell].part = T;

    // remove the base cell from the corresponding bucket
    if (F == L)
    {
        // cout << "**: delete base cell from L_bucket\n";
        /*if (!L_bucket.cell_in_bucket(base_cell))
        {
            cout << "**: base_cell: " << base_cell << " is not in L_bucket\n";
        }*/

        L_bucket.remove(base_cell, nodes_copy[base_cell].gain);
    }
    else
    {
        // cout << "**: delete base cell from R_bucket\n";
        /*if (!R_bucket.cell_in_bucket(base_cell))
        {
            cout << "**: base_cell: " << base_cell << " is not in R_bucket\n";
        }*/
        R_bucket.remove(base_cell, nodes_copy[base_cell].gain);
    }

    // Update the gain of each node on nets_copy[net_id]
    // where net_id is a net connected to the base cell
    for (int net_id : node2nets[base_cell])
    {
        if (DEBUG)
        {
            if (base_cell == 2)
            {
                cout << "gain before update = " << nodes_copy[1].gain << endl;
            }
        }

        // If there is no node in T
        if ((T == L && nets_copy[net_id].L_num == 0) || (T == R && nets_copy[net_id].R_num == 0))
        {
            // increment all free cells on nets_copy[net_id]
            for (int node_id : net2nodes[net_id])
            {
                if (free[node_id])
                {
                    if (nodes_copy[node_id].part == L)
                    {
                        // remove the node from the L_bucket
                        L_bucket.remove(node_id, nodes_copy[node_id].gain);
                    }
                    else
                    {
                        // remove the node from the R_bucket
                        R_bucket.remove(node_id, nodes_copy[node_id].gain);
                    }

                    nodes_copy[node_id].gain++;

                    if (nodes_copy[node_id].part == L)
                    {
                        // insert the node to the L_bucket
                        L_bucket.insert(node_id, nodes_copy[node_id].gain);
                    }
                    else
                    {
                        // insert the node to the R_bucket
                        R_bucket.insert(node_id, nodes_copy[node_id].gain);
                    }
                }
            }
        }

        // If there is only one node in T
        else if ((T == L && nets_copy[net_id].L_num == 1) || (T == R && nets_copy[net_id].R_num == 1))
        {
            // decrement the only T cell on nets_copy[net_id]
            for (int node_id : net2nodes[net_id])
            {
                if (free[node_id] && nodes_copy[node_id].part == T)
                {
                    if (nodes_copy[node_id].part == L)
                    {
                        // remove the node from the L_bucket
                        L_bucket.remove(node_id, nodes_copy[node_id].gain);
                    }
                    else
                    {
                        // remove the node from the R_bucket
                        R_bucket.remove(node_id, nodes_copy[node_id].gain);
                    }

                    nodes_copy[node_id].gain--;

                    if (nodes_copy[node_id].part == L)
                    {
                        // insert the node to the L_bucket
                        L_bucket.insert(node_id, nodes_copy[node_id].gain);
                    }
                    else
                    {
                        // insert the node to the R_bucket
                        R_bucket.insert(node_id, nodes_copy[node_id].gain);
                    }
                }
            }
        }

        if (DEBUG)
        {
            if (base_cell == 2)
            {
                cout << "gain before move = " << nodes_copy[1].gain << endl;
            }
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

        if (DEBUG)
        {
            if (base_cell == 2)
            {
                cout << "After move" << endl;
                cout << "net_id: " << net_id << endl;
                cout << "L_num: " << nets_copy[net_id].L_num << " R_num: " << nets_copy[net_id].R_num << endl;
                for (int node_id : net2nodes[net_id])
                {
                    // print the part of every node on the net
                    cout << "Node[" << node_id << "].part: ";
                    cout << (nodes_copy[node_id].part == L ? "L" : "R") << endl;
                }
            }
        }

        // If there is no node in F
        if ((F == L && nets_copy[net_id].L_num == 0) || (F == R && nets_copy[net_id].R_num == 0))
        {
            // decrement all free(or Locked too?) cells on nets_copy[net_id]
            for (int node_id : net2nodes[net_id])
            {
                if (free[node_id])
                {
                    if (nodes_copy[node_id].part == L)
                    {
                        // remove the node from the L_bucket
                        L_bucket.remove(node_id, nodes_copy[node_id].gain);
                    }
                    else
                    {
                        // remove the node from the R_bucket
                        R_bucket.remove(node_id, nodes_copy[node_id].gain);
                    }

                    if (DEBUG)
                    {
                        if (base_cell == 2)
                        {
                            cout << node_id << "--\n";
                            cout << "gain of " << node_id << ": " << nodes_copy[node_id].gain << endl;
                        }
                    }

                    nodes_copy[node_id].gain--;
                    if (nodes_copy[node_id].part == L)
                    {
                        // insert the node to the L_bucket
                        L_bucket.insert(node_id, nodes_copy[node_id].gain);
                    }
                    else
                    {
                        // insert the node to the R_bucket
                        R_bucket.insert(node_id, nodes_copy[node_id].gain);
                    }
                }
            }
        }
        // If there is only one node in F
        else if ((F == L && nets_copy[net_id].L_num == 1) || (F == R && nets_copy[net_id].R_num == 1))
        {

            if (DEBUG)
            {
                if (base_cell == 2)
                {
                    cout << "F == L && L_num = 1" << endl;
                    cout << " free nodes: ";
                    for (int i = 0; i < free.size(); i++)
                    {
                        if (free[i])
                        {
                            cout << i << " ";
                        }
                    }
                    cout << endl;
                }
            }

            // increment all free(or Locked too?) cells on nets_copy[net_id]
            for (int node_id : net2nodes[net_id])
            {
                if (free[node_id] && nodes_copy[node_id].part == F)
                {

                    if (nodes_copy[node_id].part == L)
                    {
                        // remove the node from the L_bucket
                        L_bucket.remove(node_id, nodes_copy[node_id].gain);
                    }
                    else
                    {
                        // remove the node from the R_bucket
                        R_bucket.remove(node_id, nodes_copy[node_id].gain);
                    }
                    nodes_copy[node_id].gain++;

                    if (DEBUG)
                    {
                        if (base_cell == 2)
                        {
                            cout << node_id << "++\n";
                            cout << "gain of " << node_id << ": " << nodes_copy[node_id].gain << endl;
                        }
                    }

                    if (nodes_copy[node_id].part == L)
                    {
                        // insert the node to the L_bucket
                        L_bucket.insert(node_id, nodes_copy[node_id].gain);
                    }
                    else
                    {
                        // insert the node to the R_bucket
                        R_bucket.insert(node_id, nodes_copy[node_id].gain);
                    }
                }
            }
        }
    }

    // Update Lpart_num_copy and Rpart_num_copy
    if (F == L)
    {
        Lpart_num_copy--;
        Rpart_num_copy++;
    }
    else
    {
        Lpart_num_copy++;
        Rpart_num_copy--;
    }

    if (DEBUG)
    {
        cout << "Gain updated\n";
    }
}

void FM_solver::solve()
{
    if (DEBUG)
    {
        cout << "Start solving\n";
    }

    // initialize using gain
    // until the number of nodes in L is equal to max
    this->solver_init();

    // Duplicate the nodes and nets
    nodes_copy = nodes;
    nets_copy = nets;

    // Duplicate Lpart_num and Rpart_num
    Lpart_num_copy = Lpart_num;
    Rpart_num_copy = Rpart_num;

    /*cout << "Data initialized\n";
    for (int i = 0; i < node_num; i++)
    {
        cout << nodes[i] << endl;
    }

    cout << endl
         << "L_bucket: " << endl;
    cout << L_bucket << endl;
    cout << endl
         << "R_bucket: " << endl;
    cout << R_bucket << endl;

    for (int i = 0; i < node_num; i++)
    {
        cout << nodes[i] << endl;
    }*/

    for (int i = 0; i < node_num - max; i++)
    {
        int base_cell = R_bucket.findMaxCell();
        // cout << "base_cell: " << base_cell << endl;
        update_gain(base_cell);
        // L_bucket.insert(base_cell, -nodes_copy[base_cell].gain);
        //  nodes_copy[base_cell].part = L;

        /*cout << "nodes_copy after " << i << "th move: " << endl;
        for (int i = 0; i < node_num; i++)
        {
            cout << nodes_copy[i] << endl;
        }

        cout << "nets_copy after " << i << "th move: " << endl;
        for (int i = 0; i < net_num; i++)
        {
            cout << nets_copy[i] << endl;
        }

        cout << endl
             << "L_bucket: " << endl;
        cout << L_bucket << endl;
        cout << endl
             << "R_bucket: " << endl;
        cout << R_bucket << endl;*/
    }

    nodes = nodes_copy;
    nets = nets_copy;
    Lpart_num = Lpart_num_copy;
    Rpart_num = Rpart_num_copy;

    // reset free to all true
    for (int i = 0; i < node_num; i++)
    {
        free[i] = true;
    }

    /*cout << "nodes after initialization: " << endl;
    for (int i = 0; i < node_num; i++)
    {
        cout << nodes[i] << endl;
    }

    cout << "nets after initialization: " << endl;
    for (int i = 0; i < net_num; i++)
    {
        cout << nets[i] << endl;
    }

    cout << endl
         << "L_bucket: " << endl;
    cout << L_bucket << endl;

    cout << endl
         << "R_bucket: " << endl;
    cout << R_bucket << endl;

    cout << "# Lpart_num: " << Lpart_num << " Rpart_num: " << Rpart_num << endl;
    cout << "# Lpart_num_copy: " << Lpart_num_copy << " Rpart_num_copy: " << Rpart_num_copy << endl;
*/
    int iter = 0;
    int last_max_total_gain = INT_MIN;

    // for debug
    bool locked_base_cell = false;

    while (true)
    {
        vector<step> steps;

        // cout << "cut size: " << cut_size(false) << endl;

        /*if (R_bucket.cell_with_such_gain(5312, 3))
        {
            cout << "5312 has gain 3 in R_bucket before solver_init\n";
        }
        if (R_bucket.cell_with_such_gain(5312, -3))
        {
            cout << "5312 has gain -3 in R_bucket before solver_init\n";
        }*/

        this->solver_init();

        /*cout << "nodes after solver_init: " << endl;
        for (int i = 0; i < node_num; i++)
        {
            cout << nodes[i] << endl;
        }

        cout << "nets after solver_init: " << endl;
        for (int i = 0; i < net_num; i++)
        {
            cout << nets[i] << endl;
        }

        cout << "L_bucket after solver_init: " << endl;
        cout << L_bucket << endl;

        cout << "R_bucket after solver_init: " << endl;
        cout << R_bucket << endl;

        cout << "Lpart_num: " << Lpart_num << " Rpart_num: " << Rpart_num << endl;
        cout << "max: " << max << " min: " << min << endl;
*/
        if (DEBUG)
        {
            cout << "Solver initialized\n";
        }

        // if total gain <=0 in all steps, terminate the loop
        bool no_gain = true;
        // Duplicate the nodes and nets
        nodes_copy = nodes;
        nets_copy = nets;

        // Duplicate Lpart_num and Rpart_num
        Lpart_num_copy = Lpart_num;
        Rpart_num_copy = Rpart_num;

        int total_gain = 0;

        // Calculate the total gain
        // The last step is unecassary since the total gain is always 0
        // If the node_num is an even number <20, the last 2 steps are unnecessary
        // int iter_num = (one_violate) ? node_num - 2 : node_num - 1;
        int iter_num = node_num - 1;
        int max_total_gain = INT_MIN;
        int max_total_gain_idx = 0;

        for (int i = 0; i < iter_num; i++)
        {

            if (DEBUG)
            {
                cout << "======= Step " << i << ", Iter " << iter << " =======" << endl;
            }

            /*cout << "**: Is L_bucket empty before find?: " << L_bucket.isEmpty() << endl;
            cout << "**: Is R_bucket empty before find?: " << R_bucket.isEmpty() << endl;

            if (R_bucket.cell_with_such_gain(5312, 3))
            {
                cout << "5312 has gain 3 in R_bucket before find\n";
            }
            if (R_bucket.cell_with_such_gain(5312, -3))
            {
                cout << "5312 has gain -3 in R_bucket before find\n";
            }*/

            // Find the base cell with the maximum gain
            int base_cell = find_base_cell();

            // cout << "# base_cell in solve: " << base_cell << endl;

            /*if (R_bucket.cell_with_such_gain(5312, 3))
            {
                cout << "5312 has gain 3 in R_bucket after find\n";
            }
            if (R_bucket.cell_with_such_gain(5312, -3))
            {
                cout << "5312 has gain -3 in R_bucket after find\n";
            }

            cout << "**: last_max_total_gain: " << last_max_total_gain << endl;
            cout << "**: base_cell: " << base_cell << endl;*/
            /*cout << "**: max_total_gain: " << max_total_gain << endl;
            cout << "**: max_total_gain_idx: " << max_total_gain_idx << endl;*/

            /*cout << "**: free[base_cell]: " << free[base_cell] << endl;
            cout << "**: nodes_copy[base_cell]: " << nodes_copy[base_cell] << endl;
            cout << "**: nodes_copy[base_cell].part: " << (nodes_copy[base_cell].part == L ? "L" : "R") << endl;
            cout << "**: nodes_copy[base_cell].gain: " << nodes_copy[base_cell].gain << endl;
            cout << "**: Is L_bucket empty?: " << L_bucket.isEmpty() << endl;
            cout << "**: Is R_bucket empty?: " << R_bucket.isEmpty() << endl;
            cout << "**: Is base cell in L_bucket?: " << L_bucket.cell_in_bucket(base_cell) << endl;
            cout << "**: Is base cell in R_bucket?: " << R_bucket.cell_in_bucket(base_cell) << endl;
            cout << "**: Is base cell in L_bucket max?: " << L_bucket.isMax(base_cell) << endl;
            cout << "**: Is base cell in R_bucket max?: " << R_bucket.isMax(base_cell) << endl;
            cout << "**: gain of base_cell in L_bucket: " << L_bucket.gain_of_cell(base_cell) << endl;
            cout << "**: gain of base_cell in R_bucket: " << R_bucket.gain_of_cell(base_cell) << endl;*/

            if (base_cell < free.size() && base_cell >= 0 && free[base_cell] == false)
            {
                cout << "base_cell: " << base_cell << " is locked" << endl;
                locked_base_cell = true;
            }

            if (base_cell == -1)
            {
                // cout << "base_cell == -1" << endl;
                break;
            }
            if (base_cell >= node_num)
            {
                cout << "base_cell out of range !!" << endl;
                cout << "base_cell: " << base_cell << endl;
                cout << "node_num: " << node_num << endl;
            }

            /*if (R_bucket.cell_with_such_gain(5312, 3))
            {
                cout << "5312 has gain 3 in R_bucket before update\n";
            }
            if (R_bucket.cell_with_such_gain(5312, -3))
            {
                cout << "5312 has gain -3 in R_bucket before update\n";
            }*/

            int gain = nodes_copy[base_cell].gain;
            Partition to_which_part = (nodes_copy[base_cell].part == L) ? R : L;
            update_gain(base_cell);

            /*if (R_bucket.cell_with_such_gain(5312, 3))
            {
                cout << "5312 has gain 3 in R_bucket after update\n";
            }
            if (R_bucket.cell_with_such_gain(5312, -3))
            {
                cout << "5312 has gain -3 in R_bucket before update\n";
            }*/

            /*cout << "**: update gain done\n"
                 << endl
                 << endl;

            cout << "**: Is base_cell in L_bucket after update?: " << L_bucket.cell_in_bucket(base_cell) << endl;
            cout << "**: Is base_cell in R_bucket after update?: " << R_bucket.cell_in_bucket(base_cell) << endl;
            cout << "**: gain of base_cell in L_bucket after update: " << L_bucket.gain_of_cell(base_cell) << endl;
            cout << "**: gain of base_cell in R_bucket after update: " << R_bucket.gain_of_cell(base_cell) << endl;

            cout << "**: Is L_bucket empty after update?: " << L_bucket.isEmpty() << endl;
            cout << "**: Is R_bucket empty after update?: " << R_bucket.isEmpty() << endl;*/

            total_gain += gain;

            // print gain, total gain, max_total_gain. Replace the previous printed value of each of them using the current value
            // cout << "gain: " << gain << " total_gain: " << total_gain << " max_total_gain: " << max_total_gain << endl;

            /*if (one_violate && i % 2 == 0)
            {
                // This step breaks the balance constraint
                // Don't need to include this in the steps
                continue;
            }*/
            steps.push_back({base_cell, gain, total_gain, to_which_part});

            // Update the maximum total gain
            if (total_gain > max_total_gain)
            {
                max_total_gain = total_gain;
                max_total_gain_idx = i;
            }

            // terminate condition update
            if (total_gain > 0)
            {
                if (DEBUG)
                    cout << "%: gain > 0\n";
                no_gain = false;
            }

            if (locked_base_cell)
            {
                cout << "!!: terminate because of locked base cell\n";
                no_gain = true;
                break;
            }

            if (DEBUG)
            {
                // print the steps
                // print the nodes_copy
                cout << "nodes_copy: " << endl;
                for (int i = 0; i < nodes_copy.size(); i++)
                {
                    cout << "Node[" << i << "]: " << nodes_copy[i] << endl;
                }
                cout << endl;

                // print the nets_copy
                cout << "nets_copy: " << endl;
                for (int i = 0; i < nets_copy.size(); i++)
                {
                    cout << "Net[" << i << "]: " << nets_copy[i] << endl;
                }
                cout << endl;

                // print the Lpart_num_copy and Rpart_num_copy
                cout << "Lpart_num_copy: " << Lpart_num_copy << " Rpart_num_copy: " << Rpart_num_copy << endl;

                // print the bucket lists
                cout << "L_bucket: " << endl;
                cout << L_bucket << endl;
                cout << endl;
                cout << "R_bucket: " << endl;
                cout << R_bucket << endl;

                // print the steps
                cout << "steps: " << endl;
                for (int i = 0; i < steps.size(); i++)
                {
                    cout << "Step[" << i << "]: " << endl;
                    cout << "move_node: " << steps[i].move_node << " self_gain: " << steps[i].self_gain << " total_gain: " << steps[i].total_gain << " to_which_part: " << steps[i].to_which_part << endl;
                }
            }
        }

        // cout << "**: for ends" << endl;

        // print all the nodes about to be moved
        /*for (int i = 0; i <= max_total_gain_idx; i++)
        {
            cout << "Node[" << steps[i].move_node << "]: " << nodes[steps[i].move_node] << endl;
        }*/

        last_max_total_gain = max_total_gain;
        /*cout << "**: max_total_gain: " << max_total_gain << endl;
        cout << "**: cut size: " << cut_size(false) << endl;*/

        if (no_gain)
            break;

        // Update the original nodes and nets;
        // don't need to calculate the gain, it will be calculated in the next iteration
        // don't need to update the bucket list, it will be updated in the next iteration
        for (int i = 0; i <= max_total_gain_idx; i++)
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

        iter++;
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

    /*if (R_bucket.cell_with_such_gain(5312, 3))
    {
        cout << "5312 has gain 3 in R_bucket before gain_init\n";
    }
    if (R_bucket.cell_with_such_gain(5312, -3))
    {
        cout << "5312 has gain -3 in R_bucket before gain_init\n";
    }*/

    gain_init();

    /*if (R_bucket.cell_with_such_gain(5312, 3))
    {
        cout << "5312 has gain 3 in R_bucket after gain_init\n";
    }
    if (R_bucket.cell_with_such_gain(5312, -3))
    {
        cout << "5312 has gain -3 in R_bucket after gain_init\n";
    }*/

    if (DEBUG)
    {
        cout << "Gain initialized\n";
        cout << "nodes_copy after gain_init: " << endl;
        for (int i = 0; i < nodes.size(); i++)
        {
            cout << "Node[" << i << "]: " << nodes[i] << endl;
        }
    }

    // if 5312 does not exceed the size of the nodes
    /*if (5312 < nodes.size())
    {
        cout << "nodes[5312].gain: " << nodes[5312].gain << endl;
    }*/

    /*if (R_bucket.cell_with_such_gain(5312, 3))
    {
        cout << "5312 has gain 3 in R_bucket before bucklist_reset\n";
    }
    if (R_bucket.cell_with_such_gain(5312, -3))
    {
        cout << "5312 has gain -3 in R_bucket before bucklist_reset\n";
    }*/

    // initialize bucket lists
    bucklist_reset();

    /*if (R_bucket.cell_with_such_gain(5312, 3))
    {
        cout << "5312 has gain 3 in R_bucket after bucklist_reset\n";
    }
    if (R_bucket.cell_with_such_gain(5312, -3))
    {
        cout << "5312 has gain -3 in R_bucket after bucklist_reset\n";
    }*/

    if (DEBUG)
    {
        cout << "Bucket lists initialized\n";
        cout << "L_bucket after bucklist_reset: " << endl;
        cout << L_bucket << endl
             << endl;
        cout << "R_bucket after bucklist_reset: " << endl;
        cout << R_bucket << endl;
    }

    // if 5312 is in the R_bucket
    /*if (R_bucket.cell_in_bucket(5312))
    {
        cout << "5312 is in R_bucket\n";
        cout << "gain of 5312 in R_bucket: " << R_bucket.gain_of_cell(5312) << endl;
    }
    else if (L_bucket.cell_in_bucket(5312))
    {
        cout << "5312 is in L_bucket\n";
        cout << "gain of 5312 in L_bucket: " << L_bucket.gain_of_cell(5312) << endl;
    }
    else
    {
        cout << "5312 is not in any bucket\n";
    }*/
}

void FM_solver::bucklist_reset()
{

    // reset bucket lists
    L_bucket.reset();
    R_bucket.reset();

    if (DEBUG)
    {
        cout << "L_bucket reset\n";
    }

    // initialize bucket lists
    for (int i = 0; i < node_num; i++)
    {
        if (DEBUG)
        {
            cout << "Node[" << i << "]: " << endl;
            cout << nodes[i] << endl;
        }

        if (nodes[i].part == L)
        {
            // L_bucket[nodes[i].gain].push_back(i);
            L_bucket.insert(i, nodes[i].gain);
            /*if (DEBUG)
            {

                // print all elements in L_bucket[nodes[i].gain]
                if (!L_bucket[nodes[i].gain].empty())
                {

                    for (int node : L_bucket[nodes[i].gain])
                    {
                        cout << nodes[i].gain << endl;
                        cout << " &&: ";
                        cout << node << " ";
                    }
                    cout << endl;
                }
            }*/
            /*if (nodes[i].gain > L_bucket.max)
                L_bucket.max = nodes[i].gain;*/
        }
        else
        {
            R_bucket.insert(i, nodes[i].gain);
            /*if (nodes[i].gain > R_bucket.max)
                R_bucket.max = nodes[i].gain;*/
        }

        if (DEBUG)
        {
            cout << "Node[" << i << "]: "
                 << "initialized" << endl;
        }
    }
}

// constructor
FM_solver::FM_solver(int net_num, int node_num, ifstream &fin) : net_num(net_num), node_num(node_num), nodes(node_num), nets(net_num), L_bucket(node_num), R_bucket(node_num), node2nets(node_num), net2nodes(net_num)
{
    if (DEBUG)
    {
        cout << "Start initializing\n";
    }

    free = vector<bool>(node_num, true);
    this->Pmax = 0;

    double raw_max = 0.55 * node_num;
    double raw_min = 0.45 * node_num;
    // The smallest upper bound for the number of nodes in one partition
    int ub = (int)raw_max;
    // int lb = (int)raw_min + 1;

    // one_violate = false;

    if (node_num < 20)
    {
        if (node_num % 2 == 0)
        {
            // one_violate = true;
            /*min = node_num / 2 - 1;
            max = node_num / 2 + 1;*/
            min = node_num / 2;
            max = node_num / 2;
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
    /*for (int i = 0; i < node_num; i++)
    {
        if (i < max)
        {
            nodes[i].setPart(L);
        }
    }*/

    /*Lpart_num = max;
    Rpart_num = node_num - max;*/
    Lpart_num = 0;
    Rpart_num = node_num;

    string temp;
    getline(fin, temp);
    for (int i = 0; i < net_num; i++)
    {
        int node_id;

        // fin >> node_id;

        getline(fin, temp);
        stringstream ss(temp);

        if (DEBUG)
        {
            cout << "ss: " << ss.str() << endl;
        }

        while (ss >> node_id)
        {
            node_id--;
            if (DEBUG)
            {
                cout << "net " << i << " ";
                cout << "node_id: " << node_id << endl;
            }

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
            if (DEBUG)
            {
                // print node2nets
                cout << "Node[" << node_id << "]'s netsize: " << endl;
                cout << node2nets[node_id].size() << endl;
            }

            if (node2nets[node_id].size() > Pmax)
                Pmax = node2nets[node_id].size();
        }
    }

    if (DEBUG)
    {
        cout << "Nodes and nets initialized\n";
    }

    // initialize bucket list
    L_bucket.nodes.resize(2 * Pmax + 1);
    R_bucket.nodes.resize(2 * Pmax + 1);

    if (DEBUG)
    {
        // print the nodes and nets
        cout << "Nodes:" << endl;
        for (int i = 0; i < nodes.size(); i++)
        {
            cout << "Node[" << i << "]: " << nodes[i] << endl;
        }
        cout << endl;

        cout << "Nets:" << endl;
        for (int i = 0; i < nets.size(); i++)
        {
            cout << "Net[" << i << "]: " << nets[i] << endl;
        }
        cout << endl;

        // print the node2nets and net2nodes
        cout << "node2nets:" << endl;
        for (int i = 0; i < node2nets.size(); i++)
        {
            cout << "Node[" << i << "]: ";
            for (int net_id : node2nets[i])
            {
                cout << net_id << " ";
            }
            cout << endl;
        }
        cout << endl;

        cout << "net2nodes:" << endl;
        for (int i = 0; i < net2nodes.size(); i++)
        {
            cout << "Net[" << i << "]: ";
            for (int node_id : net2nodes[i])
            {
                cout << node_id << " ";
            }
            cout << endl;
        }

        // print Pmax
        cout << "Pmax: " << Pmax << endl;

        // print the bucket lists
        cout << "L_bucket:" << endl;
        cout << L_bucket << endl;
        cout << "size of L_bucket: " << L_bucket.nodes.size() << endl;
        cout << endl;

        cout << "R_bucket:" << endl;
        cout << R_bucket << endl;
        cout << "size of R_bucket: " << R_bucket.nodes.size() << endl;
        cout << endl;

        cout << "max = " << this->max << " min = " << this->min << endl;
        // cout << "one_violate: " << one_violate << endl;
    }
}

// output the result to output.txt
void FM_solver::output(ostream &out)
{
    /*if (DEBUG)
    {
        out << "Partition of nodes:" << endl;
    }*/
    for (int i = 0; i < nodes.size(); i++)
    {
        /*if (DEBUG)
        {
            out << "Node[" << i << "]" << endl;
        }*/
        out << nodes[i].part << endl;
    }
}

int FM_solver::cut_size(bool copy)
{
    // copy = true -> calculate the cut size based on nets_copy
    // copy = false -> calculate the cut size based on nets

    int cut_size = 0;
    if (copy)
    {
        for (int i = 0; i < nets_copy.size(); i++)
        {
            if (nets_copy[i].L_num > 0 && nets_copy[i].R_num > 0)
            {
                cut_size++;
            }
        }
    }
    else
    {
        for (int i = 0; i < nets.size(); i++)
        {
            if (nets[i].L_num > 0 && nets[i].R_num > 0)
            {
                cut_size++;
            }
        }
    }
    return cut_size;
}

#endif