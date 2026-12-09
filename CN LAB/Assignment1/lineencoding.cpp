#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Helper function to draw a 3-level waveform (+V, 0, -V) using ASCII lines
void drawWave(string title, string bits, vector<int> sig) {
    cout << "\n=== " << title << " ===\n";
    cout << "Bits";
    for (char b : bits) cout << "  " << b << "   ";
    cout << "\n";

    int levels[3] = {1, 0, -1};
    string labels[3] = {"+V |", " 0 |", "-V |"};

    for (int r = 0; r < 3; r++) {
        int rowLvl = levels[r];
        cout << labels[r];

        for (int i = 0; i < (int)sig.size(); i++) {
            // Draw vertical transition '|' or continuous '_' between half-bits
            if (i > 0) {
                int prev = sig[i - 1], curr = sig[i];
                if (prev == curr) {
                    cout << (curr == rowLvl ? "_" : " ");
                } else {
                    bool spanMid = (rowLvl == 0) && ((prev == 1 && curr == 0) || (prev == 0 && curr == 1) || (prev == 1 && curr == -1) || (prev == -1 && curr == 1));
                    bool spanLow = (rowLvl == -1) && ((prev == 0 && curr == -1) || (prev == -1 && curr == 0) || (prev == 1 && curr == -1) || (prev == -1 && curr == 1));
                    cout << ((spanMid || spanLow) ? "|" : " ");
                }
            }
            // Draw horizontal line '__' if signal is at this row's voltage level
            cout << (sig[i] == rowLvl ? "__" : "  ");
        }
        cout << "\n";
    }
}

int main() {
    string bits;
    cout << "Enter binary data (e.g., 1011001): ";
    cin >> bits;

    // a. Unipolar NRZ (1 -> +V, 0 -> 0)
    vector<int> unipolar;
    for (char b : bits) {
        int v = (b == '1') ? 1 : 0;
        unipolar.push_back(v);
        unipolar.push_back(v);
    }
    drawWave("a. Unipolar NRZ", bits, unipolar);

    // b(i). Polar NRZ-L (1 -> +V, 0 -> -V)
    vector<int> polarNRZ;
    for (char b : bits) {
        int v = (b == '1') ? 1 : -1;
        polarNRZ.push_back(v);
        polarNRZ.push_back(v);
    }
    drawWave("b(i). Polar NRZ-L", bits, polarNRZ);

    // b(ii). Polar NRZ Inverted / NRZ-I (1 -> Invert level, 0 -> No change)
    vector<int> nrzI;
    int lvl = -1;
    for (char b : bits) {
        if (b == '1') lvl = -lvl;
        nrzI.push_back(lvl);
        nrzI.push_back(lvl);
    }
    drawWave("b(ii). Polar NRZ Inverted (NRZ-I)", bits, nrzI);

    // b(iii). Bipolar AMI (0 -> 0, 1 -> Alternates +V and -V)
    vector<int> bipolar;
    int lastOne = -1;
    for (char b : bits) {
        if (b == '0') {
            bipolar.push_back(0);
            bipolar.push_back(0);
        } else {
            lastOne = -lastOne;
            bipolar.push_back(lastOne);
            bipolar.push_back(lastOne);
        }
    }
    drawWave("b(iii). Bipolar (AMI)", bits, bipolar);

    // c(i). Manchester Encoding (0 -> +V to -V, 1 -> -V to +V)
    vector<int> manchester;
    for (char b : bits) {
        if (b == '0') {
            manchester.push_back(1);
            manchester.push_back(-1);
        } else {
            manchester.push_back(-1);
            manchester.push_back(1);
        }
    }
    drawWave("c(i). Manchester Encoding", bits, manchester);

    // c(ii). Differential Manchester (0 -> Transition at start, 1 -> No start transition; always mid-bit flip)
    vector<int> diffMan;
    int dmLvl = 1;
    for (char b : bits) {
        if (b == '0') dmLvl = -dmLvl;
        diffMan.push_back(dmLvl);
        dmLvl = -dmLvl;
        diffMan.push_back(dmLvl);
    }
    drawWave("c(ii). Differential Manchester", bits, diffMan);

    return 0;
}