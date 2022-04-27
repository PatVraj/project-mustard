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
    int count = 0;
    for(int i = 1; i < chain.size(); i++)
    {
        if(chain[i].getPrevHash() == chain[i-1].calculateHash())
        {
            for(int j = 0; j < chain[i].calculateHash().length(); j++) {
                if(chain[i-1].calculateHash()[j] == '0') {
                    count++;
                } else {
                    break;
                }
            }
            if(count != difficulty) {
                return false;
            }
        } else {
            return false;
        }
    }
    return true;
}

bool Blockchain::minePendingTransactions(string minerAddress) {
    Block B = Block(pending, time(nullptr), getLatestBlock().calculateHash());
    B.mineBlock(difficulty);
    pending.clear();
    chain.push_back(B);
    addTransaction("BFC", minerAddress, miningReward);
    return true;
}

int Blockchain::getBalanceOfAddress(string address) {
    int ret = 0;
    for(int i = 0; i < chain.size(); i++) {
        for(int j = 0; j < chain[i].getTransactions().size(); j++) {
            if(chain[i].getTransactions()[j].getReceiver() == address) {
                ret += chain[i].getTransactions()[j].getAmount();
            } else if(chain[i].getTransactions()[j].getSender() == address) {
                ret -= chain[i].getTransactions()[j].getAmount();
            }
        }
    }
    for(int i = 0; i < pending.size(); i++) {
        if(pending[i].getReceiver() == address) {
            ret += pending[i].getAmount();
        } else if(pending[i].getSender() == address) {
            ret -= pending[i].getAmount();
        }
    }
    return ret;
}

void Blockchain::prettyPrint() {
    for(int i = 0; i < chain.size(); i++) {
        cout << "Block " << i << ":" << endl;
        cout << "Previous Hash: "<<chain[i].getPrevHash() << endl;
        cout << "Hash code: " << chain[i].calculateHash() << endl;
        for(int j = 0; j < (chain[i].getTransactions()).size(); j++) {
            cout << chain[i].getTransactions()[j].toString() << endl;
        }
    }
}