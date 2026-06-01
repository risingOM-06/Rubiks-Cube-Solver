#include <bits/stdc++.h>
using namespace std;

// Defining the 6 colors using the standard color scheme
enum class Color {
    WHITE,  // UP
    ORANGE, // LEFT
    GREEN,  // FRONT
    RED,    // RIGHT
    BLUE,   // BACK
    YELLOW  // DOWN
};

// Defining the 6 faces for logical mapping
enum class Face {
    UP, LEFT, FRONT, RIGHT, BACK, DOWN
};

class RubiksCube {
private:
    // 1D vector to hold all 54 stickers of a rubiks cube
    vector<Color> state;

public:
    // Constructor: Creating a fully solved cube
    RubiksCube() {
        // Allocating space for 54 stickers
        state.resize(54);
        
        // Assigning colors face by face (9 stickers per face)
        // Indices 0-8: UP
        for (int i = 0; i < 9; i++) state[i] = Color::WHITE;
        
        // Indices 9-17: LEFT
        for (int i = 9; i < 18; i++) state[i] = Color::ORANGE;
        
        // Indices 18-26: FRONT
        for (int i = 18; i < 27; i++) state[i] = Color::GREEN;
        
        // Indices 27-35: RIGHT
        for (int i = 27; i < 36; i++) state[i] = Color::RED;
        
        // Indices 36-44: BACK
        for (int i = 36; i < 45; i++) state[i] = Color::BLUE;
        
        // Indices 45-53: DOWN
        for (int i = 45; i < 54; i++) state[i] = Color::YELLOW;
        
        cout << "Solved Cube Initialized in Memory!" << endl;
    }
    
    // testing tool to verify memory locations
    void printSticker(int index) {
        if(index >= 0 && index < 54) {
            cout << "Sticker " << index << " color code is: " 
                 << static_cast<int>(state[index]) << endl;
        }
    }

    // Rotates the UP face clockwise
    void u() {
        vector<Color> temp = state;
        // Face rotation (Indices 0-8)
        state[0] = temp[6]; state[2] = temp[0]; state[8] = temp[2]; state[6] = temp[8];
        state[1] = temp[3]; state[5] = temp[1]; state[7] = temp[5]; state[3] = temp[7];
        // Ring Shift: Front(18-20) <- Right(27-29) <- Back(36-38) <- Left(9-11)
        state[18] = temp[27]; state[19] = temp[28]; state[20] = temp[29];
        state[27] = temp[36]; state[28] = temp[37]; state[29] = temp[38];
        state[36] = temp[9];  state[37] = temp[10]; state[38] = temp[11];
        state[9]  = temp[18]; state[10] = temp[19]; state[11] = temp[20];
    }

    // Rotates the DOWN face clockwise
    void d() {
        vector<Color> temp = state;
        // Face rotation (Indices 45-53)
        state[45] = temp[51]; state[47] = temp[45]; state[53] = temp[47]; state[51] = temp[53];
        state[46] = temp[48]; state[50] = temp[46]; state[52] = temp[50]; state[48] = temp[52];
        // Ring Shift: Front(24-26) -> Right(33-35) -> Back(42-44) -> Left(15-17)
        state[24] = temp[15]; state[25] = temp[16]; state[26] = temp[17];
        state[33] = temp[24]; state[34] = temp[25]; state[35] = temp[26];
        state[42] = temp[33]; state[43] = temp[34]; state[44] = temp[35];
        state[15] = temp[42]; state[16] = temp[43]; state[17] = temp[44];
    }

    // Rotates the LEFT face clockwise
    void l() {
        vector<Color> temp = state;
        // Face rotation (Indices 9-17)
        state[9] = temp[15]; state[11] = temp[9]; state[17] = temp[11]; state[15] = temp[17];
        state[10] = temp[12]; state[14] = temp[10]; state[16] = temp[14]; state[12] = temp[16];
        // Ring Shift: Up(0,3,6) -> Front(18,21,24) -> Down(45,48,51) -> Back(44,41,38) **Note the Back inversion!
        state[0] = temp[44]; state[3] = temp[41]; state[6] = temp[38];
        state[18] = temp[0]; state[21] = temp[3]; state[24] = temp[6];
        state[45] = temp[18]; state[48] = temp[21]; state[51] = temp[24];
        state[44] = temp[45]; state[41] = temp[48]; state[38] = temp[51];
    }

    // Rotates the RIGHT face clockwise
    void r() {
        vector<Color> temp = state;
        // Face rotation (Indices 27-35)
        state[27] = temp[33]; state[29] = temp[27]; state[35] = temp[29]; state[33] = temp[35];
        state[28] = temp[30]; state[32] = temp[28]; state[34] = temp[32]; state[30] = temp[34];
        // Ring Shift: Up(2,5,8) <- Front(20,23,26) <- Down(47,50,53) <- Back(36,39,42) **Note the Back inversion!
        state[2] = temp[20]; state[5] = temp[23]; state[8] = temp[26];
        state[20] = temp[47]; state[23] = temp[50]; state[26] = temp[53];
        state[47] = temp[42]; state[50] = temp[39]; state[53] = temp[36];
        state[42] = temp[2]; state[39] = temp[5]; state[36] = temp[8];
    }

    // Rotates the FRONT face clockwise
    void f() {
        vector<Color> temp = state;
        // Face rotation (Indices 18-26)
        state[18] = temp[24]; state[20] = temp[18]; state[26] = temp[20]; state[24] = temp[26];
        state[19] = temp[21]; state[23] = temp[19]; state[25] = temp[23]; state[21] = temp[25];
        // Ring Shift: Up(6-8) -> Right(27,30,33) -> Down(47,46,45) -> Left(17,14,11) 
        state[6] = temp[17]; state[7] = temp[14]; state[8] = temp[11];
        state[27] = temp[6]; state[30] = temp[7]; state[33] = temp[8];
        state[47] = temp[27]; state[46] = temp[30]; state[45] = temp[33];
        state[17] = temp[47]; state[14] = temp[46]; state[11] = temp[45];
    }

    // Rotates the BACK face clockwise
    void b() {
        vector<Color> temp = state;
        // Face rotation (Indices 36-44)
        state[36] = temp[42]; state[38] = temp[36]; state[44] = temp[38]; state[42] = temp[44];
        state[37] = temp[39]; state[41] = temp[37]; state[43] = temp[41]; state[39] = temp[43];
        // Ring Shift: Up(0-2) <- Right(29,32,35) <- Down(53,52,51) <- Left(9,12,15)
        state[0] = temp[29]; state[1] = temp[32]; state[2] = temp[35];
        state[29] = temp[53]; state[32] = temp[52]; state[35] = temp[51];
        state[53] = temp[9]; state[52] = temp[12]; state[51] = temp[15];
        state[9] = temp[0]; state[12] = temp[1]; state[15] = temp[2];
    }

    // Prime (Counter-Clockwise) Moves
    void uPrime() { u(); u(); u(); }
    void dPrime() { d(); d(); d(); }
    void lPrime() { l(); l(); l(); }
    void rPrime() { r(); r(); r(); }
    void fPrime() { f(); f(); f(); }
    void bPrime() { b(); b(); b(); }

    // Double (180 degree) Moves
    void u2() { u(); u(); }
    void d2() { d(); d(); }
    void l2() { l(); l(); }
    void r2() { r(); r(); }
    void f2() { f(); f(); }
    void b2() { b(); b(); }

    // Checks if the cube is currently in a solved state
    bool isSolved() {
        for(int i = 0; i < 9; i++)   if(state[i] != Color::WHITE) return false;
        for(int i = 9; i < 18; i++)  if(state[i] != Color::ORANGE) return false;
        for(int i = 18; i < 27; i++) if(state[i] != Color::GREEN) return false;
        for(int i = 27; i < 36; i++) if(state[i] != Color::RED) return false;
        for(int i = 36; i < 45; i++) if(state[i] != Color::BLUE) return false;
        for(int i = 45; i < 54; i++) if(state[i] != Color::YELLOW) return false;
        
        return true;
    }

    // Converting the 54-sticker state into a single string for fast hashing
    string toString() const {
        string res = "";
        for (int i = 0; i < 54; i++) {
            switch (state[i]) {
                case Color::WHITE:  res += 'W'; break;
                case Color::ORANGE: res += 'O'; break;
                case Color::GREEN:  res += 'G'; break;
                case Color::RED:    res += 'R'; break;
                case Color::BLUE:   res += 'B'; break;
                case Color::YELLOW: res += 'Y'; break;
            }
        }
        return res;
    }

    // Applies a specific move based on an index (0-17)
    // We use this to iterate through all possible moves programmatically in our BFS
    string applyMove(int moveIndex) {
        switch(moveIndex) {
            case 0:  u(); return "U";
            case 1:  uPrime(); return "U'";
            case 2:  u2(); return "U2";
            case 3:  d(); return "D";
            case 4:  dPrime(); return "D'";
            case 5:  d2(); return "D2";
            case 6:  l(); return "L";
            case 7:  lPrime(); return "L'";
            case 8:  l2(); return "L2";
            case 9:  r(); return "R";
            case 10: rPrime(); return "R'";
            case 11: r2(); return "R2";
            case 12: f(); return "F";
            case 13: fPrime(); return "F'";
            case 14: f2(); return "F2";
            case 15: b(); return "B";
            case 16: bPrime(); return "B'";
            case 17: b2(); return "B2";
            default: return "";
        }
    }

    // Breadth-First Search to find the shortest sequence of moves to solve the cube
    string solveBFS() {
        // Queue stores pairs of {Current_Cube_State, Path_Taken_To_Get_Here}
        queue<pair<RubiksCube, string>> q;
        
        // Visited set stores the string representation of seen states to prevent infinite loops
        unordered_set<string> visited;

        // Start with the current state of the cube. The path is currently empty.
        q.push({*this, ""});
        visited.insert(this->toString());

        int nodesExpanded = 0; // Tracks how many states we check

        while (!q.empty()) {
            pair<RubiksCube, string> current = q.front();
            q.pop();
            
            RubiksCube currCube = current.first;
            string path = current.second;
            nodesExpanded++;

            // 1. Goal Check
            if (currCube.isSolved()) {
                cout << "Solution found! Checked " << nodesExpanded << " unique states." << endl;
                return path.empty() ? "Cube is already solved." : path;
            }

            // 2. Generate Children (Explore all 18 branches)
            for (int i = 0; i < 18; i++) {
                RubiksCube nextCube = currCube; // Make a copy of the current state
                string moveName = nextCube.applyMove(i); // Apply the move to the copy
                string nextStateStr = nextCube.toString(); // Hash the new state

                // 3. Cycle Detection
                if (visited.find(nextStateStr) == visited.end()) {
                    visited.insert(nextStateStr);
                    // Push the new cube state and append the move to the running path log
                    q.push({nextCube, path + moveName + " "}); 
                }
            }
        }
        return "No solution found.";
    }

    // IDDFS Algorithm -
    // Depth-Limited Search (DLS) Helper
    bool depthLimitedSearch(RubiksCube currentCube, int depthLeft, string currentPath, string& solution) {
        // 1. Goal Check
        if (currentCube.isSolved()) {
            solution = currentPath;
            return true;
        }

        // 2. Hard Stop: If we run out of allowed depth, turn around.
        if (depthLeft == 0) return false;

        // 3. Generate and explore children
        for (int i = 0; i < 18; i++) {
            RubiksCube nextCube = currentCube;       // Copy the state
            string moveName = nextCube.applyMove(i); // Apply a move

            // Dive deeper recursively
            if (depthLimitedSearch(nextCube, depthLeft - 1, currentPath + moveName + " ", solution)) {
                return true; // If a child found the solution, bubble it up!
            }
        }
        return false;
    }

    // Iterative Deepening DFS
    string solveIDDFS(int max_depth = 7) {
        string solution = "";
        
        for (int limit = 0; limit <= max_depth; limit++) {
            cout << "Currently exploring depth limit: " << limit << "..." << endl;
            
            // Kick off the DFS from the current state (*this)
            if (depthLimitedSearch(*this, limit, "", solution)) {
                return solution.empty() ? "Cube is already solved." : solution;
            }
        }
        
        return "No solution found within depth " + to_string(max_depth);
    }

    //Random Scrambler
    string randomScramble(int numMoves) {
        string scrambleStr = "";
        srand(time(0)); // Seed the random number generator
        
        for (int i = 0; i < numMoves; i++) {
            int randomMoveIndex = rand() % 18;
            scrambleStr += applyMove(randomMoveIndex) + " ";
        }
        
        return scrambleStr;
    }
};

int main() {
    RubiksCube myCube;
    
    // 1. Generate a random 6-move scramble
    int scrambleDepth = 6;
    cout << "Generating a random " << scrambleDepth << "-move scramble..." << endl;
    string appliedScramble = myCube.randomScramble(scrambleDepth);
    
    cout << "Scramble sequence: " << appliedScramble << endl;
    cout << "Is cube solved? " << (myCube.isSolved() ? "Yes" : "No") << endl;
    cout << "-----------------------------------" << endl;
    
    // 2. Solving with IDDFS algorithm
    cout << "Starting IDDFS Solver..." << endl;
    clock_t start = clock();
    
    // We set the limit to exactly our scramble depth
    string solution = myCube.solveIDDFS(scrambleDepth);
    
    clock_t end = clock();
    double time_taken = double(end - start) / double(CLOCKS_PER_SEC);
    
    cout << "-----------------------------------" << endl;
    cout << "Solution Path: " << solution << endl;
    cout << "Time taken: " << fixed << time_taken << setprecision(5) << " seconds." << endl;
    
    return 0;
}