// Name:- Paras Moond
// Entry No. :- 2024CSB1139
//
// Multi-Level Cache Simulator
// Supports:
// 1. L1 + L2 Cache
// 2. LRU Replacement Policy
// 3. FIFO Replacement Policy
// 4. Set Associativity

#include <bits/stdc++.h>

using ull = unsigned long long;
using ll = long long;

using namespace std;


// LRU Cache Structure


struct LRUCache {

    int block_size;
    int associativity;
    int num_sets;

    vector<list<ull>> cache_sets;

    vector<unordered_map<
        ull,
        list<ull>::iterator>> cache_pos;

    ll hits = 0;
    ll misses = 0;

    LRUCache(int cache_size,
             int blk_size,
             int assoc) {

        block_size = blk_size;
        associativity = assoc;

        int num_lines =
            cache_size / block_size;

        num_sets =
            num_lines / associativity;

        cache_sets.resize(num_sets);
        cache_pos.resize(num_sets);
    }

    bool access(ull addr) {

        ull block_number =
            addr / block_size;

        int set_id =
            block_number % num_sets;

        ull tag =
            block_number / num_sets;

        auto it =
            cache_pos[set_id].find(tag);

        // HIT
        if (it != cache_pos[set_id].end()) {

            hits++;

            cache_sets[set_id]
                .erase(it->second);

            cache_sets[set_id]
                .push_front(tag);

            cache_pos[set_id][tag] =
                cache_sets[set_id].begin();

            return true;
        }

        // MISS
        misses++;

        if ((int)cache_sets[set_id].size()
            == associativity) {

            ull victim =
                cache_sets[set_id].back();

            cache_sets[set_id]
                .pop_back();

            cache_pos[set_id]
                .erase(victim);
        }

        cache_sets[set_id]
            .push_front(tag);

        cache_pos[set_id][tag] =
            cache_sets[set_id].begin();

        return false;
    }
};


// FIFO Cache Structure

struct FIFOCache {

    int block_size;
    int associativity;
    int num_sets;

    vector<queue<ull>> cache_sets;

    vector<unordered_set<ull>>
        cache_present;

    ll hits = 0;
    ll misses = 0;

    FIFOCache(int cache_size,
              int blk_size,
              int assoc) {

        block_size = blk_size;
        associativity = assoc;

        int num_lines =
            cache_size / block_size;

        num_sets =
            num_lines / associativity;

        cache_sets.resize(num_sets);
        cache_present.resize(num_sets);
    }

    bool access(ull addr) {

        ull block_number =
            addr / block_size;

        int set_id =
            block_number % num_sets;

        ull tag =
            block_number / num_sets;

        // HIT
        if (cache_present[set_id]
            .find(tag)
            != cache_present[set_id].end()) {

            hits++;
            return true;
        }

        // MISS
        misses++;

        if ((int)cache_sets[set_id].size()
            == associativity) {

            ull victim =
                cache_sets[set_id].front();

            cache_sets[set_id].pop();

            cache_present[set_id]
                .erase(victim);
        }

        cache_sets[set_id]
            .push(tag);

        cache_present[set_id]
            .insert(tag);

        return false;
    }
};


// MAIN

int main() {

    ifstream in("trace.txt");

    if (!in.is_open()) {
        cerr << "trace.txt not found\n";
        return 1;
    }

    int l1_size;
    int l2_size;

    int block_size;
    int associativity;

    cout << "Enter L1 cache size: ";
    cin >> l1_size;

    cout << "Enter L2 cache size: ";
    cin >> l2_size;

    cout << "Enter block size: ";
    cin >> block_size;

    cout << "Enter associativity: ";
    cin >> associativity;


// Create Caches
 

    LRUCache L1_LRU(
        l1_size,
        block_size,
        associativity);

    LRUCache L2_LRU(
        l2_size,
        block_size,
        associativity);

    FIFOCache L1_FIFO(
        l1_size,
        block_size,
        associativity);

    FIFOCache L2_FIFO(
        l2_size,
        block_size,
        associativity);

    string type;

    ull pc;
    ull addr;

    while (in >> type >> hex >> pc >> addr) {

 
// LRU Hierarchy
 

        bool l1_lru_hit =
            L1_LRU.access(addr);

        if (!l1_lru_hit) {

            bool l2_lru_hit =
                L2_LRU.access(addr);

            // On L2 hit:
            // block already inserted
            // into L1 by L1 access()

            // On L2 miss:
            // inserted into both
        }

     
// FIFO Hierarchy
        

        bool l1_fifo_hit =
            L1_FIFO.access(addr);

        if (!l1_fifo_hit) {

            bool l2_fifo_hit =
                L2_FIFO.access(addr);

    // same logic
        }
    }

   
// RESULTS
    

    cout << "\nRESULTS \n";

    //LRU 

    cout << "\nLRU\n";

    cout << "\nL1 Cache:\n";
    cout << "Hits: "
         << L1_LRU.hits << endl;

    cout << "Misses: "
         << L1_LRU.misses << endl;

    cout << "Hit Rate: "
         << fixed << setprecision(6)
         << (double)L1_LRU.hits /
            (L1_LRU.hits
            + L1_LRU.misses)
         << endl;

    cout << "\nL2 Cache:\n";
    cout << "Hits: "
         << L2_LRU.hits << endl;

    cout << "Misses: "
         << L2_LRU.misses << endl;

    cout << "Hit Rate: "
         << fixed << setprecision(6)
         << (double)L2_LRU.hits /
            (L2_LRU.hits
            + L2_LRU.misses)
         << endl;

    //FIFO

    cout << "\nFIFO\n";

    cout << "\nL1 Cache:\n";
    cout << "Hits: "
         << L1_FIFO.hits << endl;

    cout << "Misses: "
         << L1_FIFO.misses << endl;

    cout << "Hit Rate: "
         << fixed << setprecision(6)
         << (double)L1_FIFO.hits /
            (L1_FIFO.hits
            + L1_FIFO.misses)
         << endl;

    cout << "\nL2 Cache:\n";
    cout << "Hits: "
         << L2_FIFO.hits << endl;

    cout << "Misses: "
         << L2_FIFO.misses << endl;

    cout << "Hit Rate: "
         << fixed << setprecision(6)
         << (double)L2_FIFO.hits /
            (L2_FIFO.hits
            + L2_FIFO.misses)
         << endl;

    return 0;
}