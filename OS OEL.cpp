#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Block {
    int id;
    int start;
    int size;
    bool free;
    int pid;
};

void display(vector<Block> &mem) {
    cout << "\nID\tStart\tSize\tStatus\tPID\n";
    for (auto &b : mem) {
        cout << b.id << "\t"
             << b.start << "\t"
             << b.size << "\t"
             << (b.free ? "FREE" : "ALLOC") << "\t"
             << (b.free ? "-" : to_string(b.pid)) << "\n";
    }
}

void splitBlock(vector<Block> &mem, int i, int req, int pid) {
    if (mem[i].size - req > 20) {
        Block newBlock;
        newBlock.id = mem.size();
        newBlock.start = mem[i].start + req;
        newBlock.size = mem[i].size - req;
        newBlock.free = true;
        newBlock.pid = -1;

        mem.insert(mem.begin() + i + 1, newBlock);
        mem[i].size = req;
    }

    mem[i].free = false;
    mem[i].pid = pid;
}

void mergeBlocks(vector<Block> &mem) {
    for (int i = 0; i < (int)mem.size() - 1; i++) {
        if (mem[i].free && mem[i + 1].free) {
            cout << ">>> Merging Block " << mem[i].id
                 << " and Block " << mem[i + 1].id << "\n";
            mem[i].size += mem[i + 1].size;
            mem.erase(mem.begin() + i + 1);
            i--;
        }
    }
}

void deallocate(vector<Block> &mem, int pid) {
    for (auto &b : mem) {
        if (!b.free && b.pid == pid) {
            cout << "\n>>> Deallocating P" << pid << "\n";
            b.free = true;
            b.pid = -1;
            mergeBlocks(mem);
            return;
        }
    }
    cout << "\n>>> Process P" << pid << " not found!\n";
}

void report(vector<Block> &mem) {
    int totalFree = 0, count = 0, largest = 0;

    for (auto &b : mem) {
        if (b.free) {
            totalFree += b.size;
            count++;
            if (b.size > largest) {
                largest = b.size;
            }
        }
    }

    cout << "\n--- Fragmentation Report ---\n";
    cout << "Total Free Memory: " << totalFree << " KB\n";
    cout << "Free Blocks: " << count << "\n";
    cout << "Largest Block: " << largest << " KB\n";
    cout << "External Fragmentation: " << (count > 1 ? "YES" : "NO") << "\n";
}

bool allocateFirstFit(vector<Block> &mem, int req, int pid) {
    for (int i = 0; i < (int)mem.size(); i++) {
        if (mem[i].free && mem[i].size >= req) {
            splitBlock(mem, i, req, pid);
            return true;
        }
    }
    return false;
}

bool allocateBestFit(vector<Block> &mem, int req, int pid) {
    int best = -1;

    for (int i = 0; i < (int)mem.size(); i++) {
        if (mem[i].free && mem[i].size >= req) {
            if (best == -1 || mem[i].size < mem[best].size) {
                best = i;
            }
        }
    }

    if (best != -1) {
        splitBlock(mem, best, req, pid);
        return true;
    }
    return false;
}

bool allocateWorstFit(vector<Block> &mem, int req, int pid) {
    int worst = -1;

    for (int i = 0; i < (int)mem.size(); i++) {
        if (mem[i].free && mem[i].size >= req) {
            if (worst == -1 || mem[i].size > mem[worst].size) {
                worst = i;
            }
        }
    }

    if (worst != -1) {
        splitBlock(mem, worst, req, pid);
        return true;
    }
    return false;
}

bool allocateNextFit(vector<Block> &mem, int req, int pid, int &last) {
    int count = 0;
    int i = last;

    while (count < (int)mem.size()) {
        if (mem[i].free && mem[i].size >= req) {
            splitBlock(mem, i, req, pid);
            last = i;
            return true;
        }
        i = (i + 1) % mem.size();
        count++;
    }

    return false;
}

void perfectStressTest(vector<Block> baseMem) {
    cout << "\n================ PERFECT STRESS TEST ================\n";

    vector<int> requests;
    srand(time(0));

    for (int i = 0; i < 10; i++) {
        requests.push_back(rand() % 141 + 10); // 10 to 150
    }

    vector<pair<string, vector<Block>>> algos = {
        {"FIRST FIT", baseMem},
        {"BEST FIT", baseMem},
        {"WORST FIT", baseMem},
        {"NEXT FIT", baseMem}
    };

    for (auto &algo : algos) {
        string name = algo.first;
        vector<Block> mem = algo.second;
        int last = 0;

        cout << "\n--- " << name << " STRESS TEST ---\n";

        for (int i = 0; i < (int)requests.size(); i++) {
            cout << "\nRequest " << i + 1 << ": " << requests[i] << " KB\n";

            bool allocated = false;

            if (name == "FIRST FIT") {
                allocated = allocateFirstFit(mem, requests[i], 100 + i);
            } else if (name == "BEST FIT") {
                allocated = allocateBestFit(mem, requests[i], 200 + i);
            } else if (name == "WORST FIT") {
                allocated = allocateWorstFit(mem, requests[i], 300 + i);
            } else if (name == "NEXT FIT") {
                allocated = allocateNextFit(mem, requests[i], 400 + i, last);
            }

            if (!allocated) {
                cout << ">>> FAILED\n";
            }

            display(mem);
        }

        report(mem);
    }
}

int main() {
    vector<Block> memory = {
        {0,   0,   100, true, -1},
        {1,   100, 150, true, -1},
        {2,   250, 80,  true, -1},
        {3,   330, 200, true, -1},
        {4,   530, 120, true, -1},
        {5,   650, 90,  true, -1},
        {6,   740, 60,  true, -1},
        {7,   800, 110, true, -1},
        {8,   910, 70,  true, -1},
        {9,   980, 100, true, -1}
    };

    vector<Block> mem1 = memory;
    vector<Block> mem2 = memory;
    vector<Block> mem3 = memory;
    vector<Block> mem4 = memory;

    int req[5] = {120, 80, 200, 300, 600};

    cout << "\n====== FIRST FIT ======\n";
    for (int i = 0; i < 5; i++) {
        cout << "\nAllocating P" << i + 1 << " (" << req[i] << " KB)\n";
        if (!allocateFirstFit(mem1, req[i], i + 1)) {
            cout << ">>> Allocation FAILED for P" << i + 1 << "\n";
        }
        display(mem1);
    }
    deallocate(mem1, 2);
    display(mem1);
    deallocate(mem1, 4);
    display(mem1);
    report(mem1);

    cout << "\n====== BEST FIT ======\n";
    for (int i = 0; i < 5; i++) {
        cout << "\nAllocating P" << i + 1 << " (" << req[i] << " KB)\n";
        if (!allocateBestFit(mem2, req[i], i + 1)) {
            cout << ">>> Allocation FAILED for P" << i + 1 << "\n";
        }
        display(mem2);
    }
    deallocate(mem2, 2);
    display(mem2);
    deallocate(mem2, 4);
    display(mem2);
    report(mem2);

    cout << "\n====== WORST FIT ======\n";
    for (int i = 0; i < 5; i++) {
        cout << "\nAllocating P" << i + 1 << " (" << req[i] << " KB)\n";
        if (!allocateWorstFit(mem3, req[i], i + 1)) {
            cout << ">>> Allocation FAILED for P" << i + 1 << "\n";
        }
        display(mem3);
    }
    deallocate(mem3, 2);
    display(mem3);
    deallocate(mem3, 4);
    display(mem3);
    report(mem3);

    cout << "\n====== NEXT FIT ======\n";
    int last = 0;
    for (int i = 0; i < 5; i++) {
        cout << "\nAllocating P" << i + 1 << " (" << req[i] << " KB)\n";
        if (!allocateNextFit(mem4, req[i], i + 1, last)) {
            cout << ">>> Allocation FAILED for P" << i + 1 << "\n";
        }
        display(mem4);
    }
    deallocate(mem4, 2);
    display(mem4);
    deallocate(mem4, 4);
    display(mem4);
    report(mem4);

    perfectStressTest(memory);

    return 0;
}
