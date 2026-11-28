#include <bits/stdc++.h>
using namespace std;

static const int TOTAL_CARDS = 20;
static const int FULL_MASK = (1 << TOTAL_CARDS) - 1;

int colour[TOTAL_CARDS];
int value_[TOTAL_CARDS];
int colourMask[4]; // 0:R,1:Y,2:G,3:B

unordered_map<long long, int> memo;

// dp(aMask, bMask, lead): returns # of rounds A wins from this state
int dp(int aMask, int bMask, int lead) {
    if (aMask == 0 && bMask == 0) return 0;

    long long key = ( (long long)aMask << 32 ) | ( (long long)bMask << 1 ) | lead;
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;

    int result;

    if (lead == 0) {
        // A leads
        int best = -1;

        int aHand = aMask;
        while (aHand) {
            int caBit = aHand & -aHand;
            int caIdx = __builtin_ctz(caBit);
            aHand ^= caBit;

            int newAMask = aMask ^ caBit;
            int colA = colour[caIdx];
            int valA = value_[caIdx];

            bool bHasColour = (bMask & colourMask[colA]) != 0;
            int bLegalMask = bHasColour ? (bMask & colourMask[colA]) : bMask;

            int minOverB = INT_MAX;

            int bHand = bLegalMask;
            while (bHand) {
                int cbBit = bHand & -bHand;
                int cbIdx = __builtin_ctz(cbBit);
                bHand ^= cbBit;

                int newBMask = bMask ^ cbBit;

                bool aWinsRound;
                if (!bHasColour) {
                    aWinsRound = true;
                } else {
                    int valB = value_[cbIdx];
                    aWinsRound = (valA > valB);
                }

                int nextLead = aWinsRound ? 0 : 1;
                int aWins = (aWinsRound ? 1 : 0) + dp(newAMask, newBMask, nextLead);

                minOverB = min(minOverB, aWins);
            }

            best = max(best, minOverB);
        }

        result = best;

    } else {
        // B leads
        int best = INT_MAX;

        int bHand = bMask;
        while (bHand) {
            int cbBit = bHand & -bHand;
            int cbIdx = __builtin_ctz(cbBit);
            bHand ^= cbBit;

            int newBMask = bMask ^ cbBit;
            int colB = colour[cbIdx];
            int valB = value_[cbIdx];

            bool aHasColour = (aMask & colourMask[colB]) != 0;
            int aLegalMask = aHasColour ? (aMask & colourMask[colB]) : aMask;

            int maxOverA = -1;

            int aHand = aLegalMask;
            while (aHand) {
                int caBit = aHand & -aHand;
                int caIdx = __builtin_ctz(caBit);
                aHand ^= caBit;

                int newAMask = aMask ^ caBit;

                bool aWinsRound;
                if (!aHasColour) {
                    aWinsRound = false;
                } else {
                    int valA = value_[caIdx];
                    aWinsRound = (valA > valB);
                }

                int nextLead = aWinsRound ? 0 : 1;
                int aWins = (aWinsRound ? 1 : 0) + dp(newAMask, newBMask, nextLead);

                maxOverA = max(maxOverA, aWins);
            }

            best = min(best, maxOverA);
        }

        result = best;
    }

    memo[key] = result;
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Initialize card metadata
    for (int i = 0; i < TOTAL_CARDS; i++) {
        colour[i] = i / 5;
        value_[i] = i % 5 + 1;
    }
    for (int c = 0; c < 4; c++) {
        int mask = 0;
        for (int v = 0; v < 5; v++) {
            mask |= 1 << (c * 5 + v);
        }
        colourMask[c] = mask;
    }

    string line;
    while (true) {
        if (!getline(cin, line)) break;
        if (line.size() == 0) continue;
        if (line[0] == '*') break;

        stringstream ss(line);
        string token;
        int aMask = 0;

        while (ss >> token) {
            char colChar = token[0];
            int col = (colChar == 'R' ? 0 :
                       colChar == 'Y' ? 1 :
                       colChar == 'G' ? 2 : 3);
            int val = token[1] - '0';
            int idx = col * 5 + (val - 1);
            aMask |= 1 << idx;
        }

        int bMask = FULL_MASK ^ aMask;

        int result = dp(aMask, bMask, 0);
        cout << result << "\n";
    }

    return 0;
}