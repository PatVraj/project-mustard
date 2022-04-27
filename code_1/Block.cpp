#include<iostream>
#include <sstream>


#include "Transaction.hpp"
#include "Block.hpp"
#include "sha256.hpp"

using namespace std;

Block::Block(vector<Transaction> _transactions, time_t _timestamp, string _previousHash) {
    nonce = -1;
    transactions = _transactions;
    previousHash = _previousHash;
    timestamp = _timestamp;
    hash = calculateHash();
}

void Block::setPreviousHash(string _previousHash) {
    // TODO
    previousHash = _previousHash;
}

string Block::getPrevHash()
{
    return previousHash;
}
vector<Transaction> Block::getTransactions() {
    return transactions;
}
string Block::calculateHash() {
    string con = "" + nonce + previousHash + to_string(timestamp);
    for(int i = 0; i < transactions.size(); i++)
    {
        con += transactions[i].getSender() + to_string(transactions[i].getAmount()) + transactions[i].getReceiver(); 
    }
    return con;   
}

void Block::mineBlock(unsigned int difficulty) 
{
    // i dont know if i did this right
    string test = calculateHash();
    int count = 0;
    while(true) {
        for(int i = 0; i < test.length(); i++) {
            if(test[i] == '0') {
                count++;
            } else {
                break;
            }
        }
        if (count == difficulty) {
             break;
        } else {
            test = calculateHash();
            nonce++;
        }
    }    
}

string Block::toString() {
    // TODO
    return "";
}