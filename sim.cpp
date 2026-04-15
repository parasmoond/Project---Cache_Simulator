// Name:- Paras Moond Entry No. :- 2024CSB1139
// This file is used To Read and Analyze  the trace.txt file , then simulate the cache
//  , like how many hits , misses and hit rates ,
// by different replacement policies - lru , fifo .

#include <bits/stdc++.h>
using namespace std;

int main() {
    ifstream in("trace.txt");

    int cache_size, block_size;
    cout << "Enter cache size (bytes): ";
    cin >> cache_size;
    cout << "Enter block size (bytes): ";
    cin >> block_size;

    int capacity = cache_size / block_size;

    //LRU 
    list<long long> lru_cache;
    unordered_map<long long, list<long long>::iterator> lru_pos;

    long long lru_hits = 0, lru_misses = 0;

    // FIFO
    queue<long long> fifo_cache;
    unordered_set<long long> fifo_set;

    long long fifo_hits = 0, fifo_misses = 0;

    string type;
    unsigned long long pc, addr;

    while (in >> type >> hex >> pc >> addr) {
        long long block = addr / block_size;

        // LRU
        if (lru_pos.find(block) != lru_pos.end()) {
            lru_hits++;
            lru_cache.erase(lru_pos[block]);
            lru_cache.push_front(block);
            lru_pos[block] = lru_cache.begin();
        } else {
            lru_misses++;
            if ((int)lru_cache.size() == capacity) {
                long long lru = lru_cache.back();
                lru_cache.pop_back();
                lru_pos.erase(lru);
            }
            lru_cache.push_front(block);
            lru_pos[block] = lru_cache.begin();
        }

        // FIFO
        if (fifo_set.find(block) != fifo_set.end()) {
            fifo_hits++;
        } else {
            fifo_misses++;
            if ((int)fifo_cache.size() == capacity) {
                long long old = fifo_cache.front();
                fifo_cache.pop();
                fifo_set.erase(old);
            }
            fifo_cache.push(block);
            fifo_set.insert(block);
        }
    }

    cout << "\n===== RESULTS =====\n";

    cout << "\nLRU:\n";
    cout << "Hits: " << lru_hits << endl;
    cout << "Misses: " << lru_misses << endl;
    cout << "Hit Rate: " << (double)lru_hits / (lru_hits + lru_misses) << endl;

    cout << "\nFIFO:\n";
    cout << "Hits: " << fifo_hits << endl;
    cout << "Misses: " << fifo_misses << endl;
    cout << "Hit Rate: " << (double)fifo_hits / (fifo_hits + fifo_misses) << endl;

    return 0;
}