#include <bits/stdc++.h>
#include "cudd.h"

using namespace std;

struct val{
    int index;
    char letter;
};

typedef val val;

int main(int argc, char* argv[]) {
    
    DdManager *gbm;
    gbm = Cudd_Init(0, 0, CUDD_UNIQUE_SLOTS, CUDD_CACHE_SLOTS, 0);
    int minNodeCount = INT_MAX;  // should be modifided
    
    string boolEq;
    string order;

    ifstream input(argv[1]);
    ofstream output(argv[2]);

    int numOfOrder = 0;
    vector<val> valOrder;

    char UtoL;

    getline(input, boolEq);
    boolEq.pop_back();

    vector<string> ele;

    cout << boolEq << endl;

    while(getline(input, order)){
        order.pop_back();
        for(int i = 0; i < order.size();i++){
            valOrder.push_back({i, order[i]});
            cout << i << " " << order[i] << endl;
        }

        cout << order << endl;

        // cout << valOrder[valOrder.size()-1] << end;

        // build  bdd
        DdNode *bdd;
        bdd = Cudd_ReadLogicZero(gbm);
        Cudd_Ref(bdd); // update the ref count for the node just created.

        string boolEqTemp;
        string vtemp;
        
        boolEqTemp = boolEq;
        boolEqTemp.push_back('.');

        cout << "origin: " << boolEq << endl;
        cout << "temp: " << boolEqTemp << endl;

        if (numOfOrder == 0)  // for the first time, we need to obtain every sop element
        // for example, if the boolEquation is ab+cd, then 'ab' and 'cd' are the elements.
        // elements are stored in the 'ele' vector
        while(1){
            vtemp = boolEqTemp.substr(0, boolEqTemp.find("+"));
            ele.push_back(vtemp);
            boolEqTemp = boolEqTemp.substr(boolEqTemp.find("+")+1, boolEqTemp.length());
            if(vtemp[vtemp.size()-1] == '.'){
                boolEqTemp.pop_back();
                ele.pop_back();
                ele.push_back(boolEqTemp);
                break;
            }
        }

        cout << "ele size: " << ele.size() << endl;
        for(int i = 0; i < ele.size(); i++){
            cout << ele[i] << endl;
        }

        for(int i = 0; i<ele.size(); i++){
            DdNode *temp1;
            temp1 = Cudd_ReadOne(gbm);
            Cudd_Ref(temp1);

            for (int j = 0; j < ele[i].size(); j++){
                bool up = 0;
                if(isupper(ele[i][j])){
                    UtoL = tolower(ele[i][j]);
                    ele[i][j] = UtoL;
                    up = 1;
                }

                int mem;
                for (int k = 0; k<valOrder.size(); k++){
                    if(valOrder[k].letter == ele[i][j]){
                        mem = valOrder[k].index;
                        break;
                    }
                }
                DdNode *temp2;
                temp2 = Cudd_bddIthVar(gbm, mem);
                if(up){
                    temp2 = Cudd_Not(temp2);
                }

                DdNode *tempAnd = Cudd_bddAnd(gbm, temp1, temp2);
                Cudd_Ref(tempAnd);
                Cudd_RecursiveDeref(gbm, temp1);
                temp1 = tempAnd;
            }

            // ele.clear();

            DdNode *tempOr = Cudd_bddOr(gbm, bdd, temp1);
            Cudd_Ref(tempOr);
            Cudd_RecursiveDeref(gbm, bdd);
            Cudd_RecursiveDeref(gbm, temp1);
            bdd = tempOr;
        }

        Cudd_Ref(bdd);

        DdNode *add = Cudd_BddToAdd(gbm, bdd);
        Cudd_Ref(add);

        Cudd_RecursiveDeref(gbm, bdd);

        int nodeNum = Cudd_DagSize(add);
        if(nodeNum < minNodeCount){
            minNodeCount = nodeNum;
        }

        cout << "The " << numOfOrder+1 <<  " order has " << nodeNum << " nodes" << endl;

        valOrder.clear();
        numOfOrder++;
    }
    output << minNodeCount << endl;

    Cudd_Quit(gbm);
    input.close();
    output.close();
    return 0;
}