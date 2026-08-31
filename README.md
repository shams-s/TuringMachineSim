# Turing Machine Simulator
 
A one-tape, one-track, two-way infinite tape, deterministic Turing Machine simulator written in C++. This was the sole project from my Theory of Computation II class in the spring semester. After going through the basics of TMs, special TMs and undecidability, we were given the project brief and allowed to use any language of our choosing, I chose to do this in C++ as that's what I'm most comfortable in for now.
 
## Features
 
- Reads a TM definition from a user-specified input file
- Simulates the machine on a user-provided input word
- Prints the sequence of instantaneous descriptions (IDs) the machine passes through, one per line
- Clearly indicates whether the input string is **accepted** or **not accepted**
- Detects halting on an undefined `(state, symbol)` transition and reports the string as not accepted
- Supports interrupting a looping computation without crashing the simulator
- After each run, prompts the user to test another input string on the same machine

