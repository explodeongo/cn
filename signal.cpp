#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ─────────────────────────────────────────
// 1. NRZ-I: Start HIGH, invert on every 1
// ─────────────────────────────────────────
int nrzi(string bits) {
    int transitions = 0, level = 1;
    for (int i = 0; i < bits.size(); i++) {
        int prev = level;
        if (bits[i] == '1') level = 1 - level;
        if (level != prev) transitions++;
    }
    return transitions;
}

// ─────────────────────────────────────────
// 2. NRZ-L: 1=High, 0=Low
// ─────────────────────────────────────────
int nrzl(string bits) {
    int transitions = 0;
    for (int i = 1; i < bits.size(); i++)
        if (bits[i] != bits[i-1]) transitions++;
    return transitions;
}

// ─────────────────────────────────────────
// 3. Bipolar AMI: 0=zero, 1=alternates +/-
// ─────────────────────────────────────────
int bipolarAMI(string bits) {
    int transitions = 0, pol = 1;
    vector<int> sig(bits.size());
    for (int i = 0; i < bits.size(); i++) {
        if (bits[i] == '1') { sig[i] = pol; pol = -pol; }
        else sig[i] = 0;
    }
    for (int i = 1; i < bits.size(); i++)
        if (sig[i] != sig[i-1]) transitions++;
    return transitions;
}

// ─────────────────────────────────────────
// 4. Pseudoternary: 1=zero, 0=alternates +/-
// ─────────────────────────────────────────
int pseudoternary(string bits) {
    int transitions = 0, pol = 1;
    vector<int> sig(bits.size());
    for (int i = 0; i < bits.size(); i++) {
        if (bits[i] == '0') { sig[i] = pol; pol = -pol; }
        else sig[i] = 0;
    }
    for (int i = 1; i < bits.size(); i++)
        if (sig[i] != sig[i-1]) transitions++;
    return transitions;
}

// ─────────────────────────────────────────
// 5. Manchester: 1=Low→High, 0=High→Low
// ─────────────────────────────────────────
int manchester(string bits) {
    int transitions = 0;
    vector<int> sig;
    for (int i = 0; i < bits.size(); i++) {
        if (bits[i] == '1') { sig.push_back(0); sig.push_back(1); }
        else                 { sig.push_back(1); sig.push_back(0); }
    }
    for (int i = 1; i < sig.size(); i++)
        if (sig[i] != sig[i-1]) transitions++;
    return transitions;
}

// ─────────────────────────────────────────
// 6. Differential Manchester:
//    Always mid-bit transition
//    0 = transition at START of bit
//    1 = NO transition at start of bit
// ─────────────────────────────────────────
int diffManchester(string bits) {
    int transitions = 0, cur = 1;
    vector<int> sig;
    for (int i = 0; i < bits.size(); i++) {
        if (bits[i] == '0') cur = 1 - cur; // start-of-bit transition for 0
        sig.push_back(cur);                  // first half
        cur = 1 - cur;                       // mid-bit transition (always)
        sig.push_back(cur);                  // second half
    }
    for (int i = 1; i < sig.size(); i++)
        if (sig[i] != sig[i-1]) transitions++;
    return transitions;
}

// ─────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────
int main() {
    string bits = "10000101111";

    cout << "Input: " << bits << "\n";
    cout << "===========================================\n";
    cout << "1. NRZ-I (NRZ)      : " << nrzi(bits)          << " transitions\n";
    cout << "2. NRZ-L            : " << nrzl(bits)           << " transitions\n";
    cout << "3. Bipolar AMI      : " << bipolarAMI(bits)     << " transitions\n";
    cout << "4. Pseudoternary    : " << pseudoternary(bits)  << " transitions\n";
    cout << "5. Manchester       : " << manchester(bits)     << " transitions\n";
    cout << "6. Diff. Manchester : " << diffManchester(bits) << " transitions\n";
    cout << "===========================================\n";

    return 0;
}