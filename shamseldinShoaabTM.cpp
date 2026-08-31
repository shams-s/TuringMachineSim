//Shamseldin Shoaab
//CSci365
//3-11-26
//ONE TAPE ONE TRACK TURING MACHINE


#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <vector>


// States: non-negative ints, or -1 for final state, "f"
//         'B' for the blank states
static const int FINAL_STATE = -1;
static const char BLANK = 'B';

struct Transition {
    int  newState;
    char newSymbol;
    char direction; // 'L' or 'R'
};

using TransitionKey = std::pair<int, char>;
using TransitionMap = std::map<TransitionKey, Transition>;

//Parsing 

// Returns FINAL_STATE for "f", int otherwise. Throws on bad input.
int parseState(const std::string& s) {
    if (s == "f") return FINAL_STATE;
    for (char c : s)
        if (!isdigit(c) && !(c == '-'))
            throw std::runtime_error("Invalid state '" + s + "' — must be integer or 'f'");
    return std::stoi(s);
}

// Load TM from file. Returns false on failure.
bool loadTM(const std::string& filename, TransitionMap& transitions) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "  Error: cannot open '" << filename << "'\n";
        return false;
    }
    transitions.clear();
    std::string line;
    int lineno = 0;
    while (std::getline(file, line)) {
        ++lineno;
        // Strip inline comment
        auto commentPos = line.find("//");
        if (commentPos != std::string::npos)
            line = line.substr(0, commentPos);
        // Trim whitespace
        std::istringstream iss(line);
        std::string tok;
        std::vector<std::string> tokens;
        while (iss >> tok) tokens.push_back(tok);
        if (tokens.empty()) continue;
        if (tokens.size() < 5)
            throw std::runtime_error("Line " + std::to_string(lineno) +
                ": expected 5 fields, got " + std::to_string(tokens.size()));
        int  curState  = parseState(tokens[0]);
        char curSym    = tokens[1][0];
        int  newState  = parseState(tokens[2]);
        char newSym    = tokens[3][0];
        char dir       = toupper(tokens[4][0]);
        if (dir != 'L' && dir != 'R')
            throw std::runtime_error("Line " + std::to_string(lineno) +
                ": direction must be L or R, got '" + tokens[4] + "'");
        TransitionKey key = {curState, curSym};
        if (transitions.count(key))
            throw std::runtime_error("Line " + std::to_string(lineno) +
                ": duplicate transition for this (state, symbol) pair");
        transitions[key] = {newState, newSym, dir};
    }
    return true;
}

//Tape 
//represented as a map of int-keys and char-vals 

class Tape {
public:
    std::map<int, char> cells;
    int head = 0;

    void load(const std::string& word) {
        cells.clear();
        head = 0;
        for (int i = 0; i < (int)word.size(); ++i)
            cells[i] = word[i];
    }

    char read() const {
        auto it = cells.find(head);
        return it != cells.end() ? it->second : BLANK;
    }

    void write(char sym) 
        { cells[head] = sym; }

    void move(char dir) 
        { head += (dir == 'R') ? 1 : -1; }

    // Build ID string: left of head [state] symbol at head and right
    std::string idString(int state) const {
        std::string stateName = (state == FINAL_STATE) ? "f" : std::to_string(state);

        if (cells.empty())
            return "[" + stateName + "]" + BLANK;

        int lo = cells.begin()->first;
        int hi = cells.rbegin()->first;
        lo = std::min(lo, head);
        hi = std::max(hi, head);

        // Build left part (lo..head-1), strip leading blanks
        std::string left;
        for (int p = lo; p < head; ++p) {
            auto it = cells.find(p);
            left += (it != cells.end()) ? it->second : BLANK;
        }
        // Strip leading blanks from left
        size_t lstart = left.find_first_not_of(BLANK);
        left = (lstart == std::string::npos) ? "" : left.substr(lstart);

        // Build right part (head..hi), strip trailing blanks
        std::string right;
        for (int p = head; p <= hi; ++p) {
            auto it = cells.find(p);
            right += (it != cells.end()) ? it->second : BLANK;
        }
        size_t rend = right.find_last_not_of(BLANK);
        right = (rend == std::string::npos) ? std::string(1, BLANK) : right.substr(0, rend + 1);

        return left + "[" + stateName + "]" + right;
    }
};

// ── Simulator 

enum class RunResult { ACCEPT, REJECT, INTERRUPTED };

RunResult runTM(const TransitionMap& transitions, const std::string& inputWord) {
    static const int MAX_STEPS = 100000;

    Tape tape;
    tape.load(inputWord);
    int state = 0;
    int steps = 0;

    while (true) {
        std::cout << tape.idString(state) << "\n";

        if (state == FINAL_STATE) {
            std::cout << "\n*** ACCEPTED ***\n";
            return RunResult::ACCEPT;
        }

        char sym = tape.read();
        auto it = transitions.find({state, sym});

        if (it == transitions.end()) {
            std::cout << "\n*** REJECTED (no transition for state "
                      << state << ", symbol '" << sym << "') ***\n";
            return RunResult::REJECT;
        }

        const Transition& t = it->second;
        tape.write(t.newSymbol);
        tape.move(t.direction);
        state = t.newState;

        if (++steps % MAX_STEPS == 0) {
            std::cout << "\n[" << steps << " steps — possible infinite loop. Continue? (y/n): ";
            std::string ans;
            std::getline(std::cin, ans);
            if (ans != "y" && ans != "Y") {
                std::cout << "*** STOPPED BY USER ***\n";
                return RunResult::INTERRUPTED;
            }
        }
    }
}

//testing

int main() {
    std::cout << "\n";
    std::cout << "  Deterministic Turing Machine Simulator\n";
    std::cout << "  (Press n during a run to stop a looping TM)\n";
    std::cout << "\n";

    TransitionMap transitions;

    // Load TM file
    while (true) {
        std::cout << "\nEnter TM file name: ";
        std::string filename;
        std::getline(std::cin, filename);
        if (filename.empty()) continue;
        try {
            if (loadTM(filename, transitions)) {
                std::cout << "Loaded " << transitions.size()
                          << " transition(s) from '" << filename << "'.\n";
                break;
            }
        } catch (const std::exception& e) {
            std::cout << "  Parse error: " << e.what() << "\n";
        }
        std::cout << "  Try a different file? (y/n): ";
        std::string ans;
        std::getline(std::cin, ans);
        if (ans != "y" && ans != "Y") return 1;
    }

    // Input loop
    while (true) {
        std::cout << "\nEnter input word (blank for empty string, or 'quit' to exit): ";
        std::string word;
        std::getline(std::cin, word);

        if (word == "quit" || word == "q") {
            std::cout << "Goodbye.\n";
            break;
        }

        std::cout << "\nRunning on input: '"
                  << (word.empty() ? "ε (empty)" : word) << "'\n";
        std::cout << "------------------------------------------------------------\n";

        RunResult result = runTM(transitions, word);

        std::cout << "------------------------------------------------------------\n";
        if (result == RunResult::ACCEPT)
            std::cout << "Result: '" << word << "' IS in the language.\n";
        else if (result == RunResult::REJECT)
            std::cout << "Result: '" << word << "' is NOT in the language.\n";
        else
            std::cout << "Result: computation stopped (loop or user interrupt).\n";
    }

    return 0;
}