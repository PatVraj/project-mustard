#include<iostream>
#include <sstream>

#include "Transaction.hpp"
#include "Block.hpp"
#include "Blockchain.hpp"
#include<vector>

using namespace std;

Blockchain::Blockchain() {
    Transaction genesis("BFC","BFC",0);
    pending.push_back(genesis);

    Block gBlock(pending, time(nullptr), "In the beginning..");
    chain.push_back(gBlock);

    Transaction freeMoney("BFC","make money by mining",0);
    pending.push_back(freeMoney);

    difficulty = 4;
    miningReward = 10;
}

Block Blockchain::getLatestBlock() { 
    return chain.back();
}

void Blockchain::addTransaction(string src, string dst, int coins) {
//    Given an input (src, dst, coins), traverse the blockchain to compute the balance associated
//     with the address \src". You can use the function \getBalanceOfAddress" for this purpose.
//     If the balance of the \src" address it is greater than the number of \coins" transferred,
//     add this transaction to the list of pending transactions. If not, print an error message.
    int balence = getBalanceOfAddress(src);
    if(balence > coins)
    {
        Transaction add = Transaction(src, dst, coins);
        pending.push_back(add);
    }
}


bool Blockchain::isChainValid() 
{ 
//     Traverse the blockchain from the second block, and verify whether hashcode of previous
// block matches the hashcode stored in the variable \previousHash". Moreover, check if the
// rst #diculty characters in all of the hashCodes (except the rst block) are 0's. If any
// of these checks fail, return false.
    for(int i = 1; i < chain.size(); i++)
    {
        if(chain[i].getPrevHash() == chain[i-1].calculateHash())
        {
            
        }
    }
    return true;
}

bool Blockchain::minePendingTransactions(string minerAddress) {
    // TODO
    return true;
}

int Blockchain::getBalanceOfAddress(string address) {
    // TODO
    return 100;
}

void Blockchain::prettyPrint() {
    // TODO
}