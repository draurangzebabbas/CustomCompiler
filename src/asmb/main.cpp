/**
 * asmb.cpp — Windows-native interpreter for the custom assembly language
 * produced by comp.exe (the course compiler).
 *
 * Instruction set (from target_keywords.h + backend.cpp):
 *
 *   PUSH              — push a new stack frame (value 0)
 *   POP               — pop top of stack
 *   LOAD  <int|var>   — load integer literal or variable value into accumulator
 *   STORE <var>       — store accumulator into named variable
 *   STACKW <n>        — write accumulator to stack[top - n]
 *   STACKR <n>        — read stack[top - n] into accumulator
 *   ADD   <var>       — accumulator = accumulator + var
 *   SUB   <var>       — accumulator = accumulator - var
 *   MULT  <int|var>   — accumulator = accumulator * var (also used for negation: MULT -1)
 *   DIV   <var>       — accumulator = accumulator / var
 *   WRITE <var>       — print variable value to stdout
 *   READ  <var>       — read integer from stdin into variable
 *   BR    <label>     — unconditional jump
 *   BRZPOS <label>    — jump if accumulator >= 0  (break if zero or positive)
 *   BRZNEG <label>    — jump if accumulator <= 0  (break if zero or negative)
 *   BRPOS  <label>    — jump if accumulator > 0
 *   BRNEG  <label>    — jump if accumulator < 0
 *   BRZERO <label>    — jump if accumulator == 0
 *   NOOP              — no operation (used as jump target)
 *   STOP              — halt execution
 *
 *   Variable declarations appear at the end of the file as:
 *       <name> <initial_value>    e.g.   T0 0
 *
 *   Label declarations appear inline as:
 *       <name>: NOOP              e.g.   L0: NOOP
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include <algorithm>
#include <cstdlib>

// ─── Data structures ────────────────────────────────────────────────────────

struct Instruction {
    std::string op;      // opcode or label definition marker
    std::string arg;     // optional argument (may be empty)
    int line_no;         // original file line for error messages
};

// ─── Helper ─────────────────────────────────────────────────────────────────

static bool is_integer(const std::string& s) {
    if (s.empty()) return false;
    size_t start = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    if (start == s.size()) return false;
    for (size_t i = start; i < s.size(); i++)
        if (!std::isdigit((unsigned char)s[i])) return false;
    return true;
}

// ─── Interpreter ────────────────────────────────────────────────────────────

class Interpreter {
public:
    explicit Interpreter(const std::string& filename) {
        load_program(filename);
    }

    void run() {
        int acc = 0;             // accumulator register
        int ip  = 0;             // instruction pointer

        while (ip < (int)instructions.size()) {
            const Instruction& instr = instructions[ip];
            const std::string& op    = instr.op;
            const std::string& arg   = instr.arg;

            // ── Stack operations ──────────────────────────────────────────
            if (op == "PUSH") {
                data_stack.push_back(0);
                ip++; continue;
            }
            if (op == "POP") {
                if (data_stack.empty())
                    fatal("POP on empty stack", instr.line_no);
                data_stack.pop_back();
                ip++; continue;
            }

            // ── Load / Store ──────────────────────────────────────────────
            if (op == "LOAD") {
                if (is_integer(arg)) {
                    acc = std::stoi(arg);
                } else {
                    acc = get_var(arg, instr.line_no);
                }
                ip++; continue;
            }
            if (op == "STORE") {
                set_var(arg, acc, instr.line_no);
                ip++; continue;
            }

            // ── Stack read / write ────────────────────────────────────────
            if (op == "STACKW") {
                int n = std::stoi(arg);
                int idx = (int)data_stack.size() - 1 - n;
                if (idx < 0)
                    fatal("STACKW index out of bounds", instr.line_no);
                data_stack[idx] = acc;
                ip++; continue;
            }
            if (op == "STACKR") {
                int n = std::stoi(arg);
                int idx = (int)data_stack.size() - 1 - n;
                if (idx < 0)
                    fatal("STACKR index out of bounds", instr.line_no);
                acc = data_stack[idx];
                ip++; continue;
            }

            // ── Arithmetic ────────────────────────────────────────────────
            if (op == "ADD") {
                int val = is_integer(arg) ? std::stoi(arg) : get_var(arg, instr.line_no);
                acc += val;
                ip++; continue;
            }
            if (op == "SUB") {
                int val = is_integer(arg) ? std::stoi(arg) : get_var(arg, instr.line_no);
                acc -= val;
                ip++; continue;
            }
            if (op == "MULT") {
                int val = is_integer(arg) ? std::stoi(arg) : get_var(arg, instr.line_no);
                acc *= val;
                ip++; continue;
            }
            if (op == "DIV") {
                int val = is_integer(arg) ? std::stoi(arg) : get_var(arg, instr.line_no);
                if (val == 0)
                    fatal("Division by zero", instr.line_no);
                acc /= val;
                ip++; continue;
            }

            // ── I/O ───────────────────────────────────────────────────────
            if (op == "WRITE") {
                std::cout << get_var(arg, instr.line_no) << "\n";
                ip++; continue;
            }
            if (op == "READ") {
                int val;
                std::cin >> val;
                set_var(arg, val, instr.line_no);
                ip++; continue;
            }

            // ── Branching ─────────────────────────────────────────────────
            if (op == "BR") {
                ip = get_label(arg, instr.line_no); continue;
            }
            if (op == "BRZPOS") {   // branch if acc >= 0  (zero OR positive)
                if (acc >= 0) { ip = get_label(arg, instr.line_no); continue; }
                ip++; continue;
            }
            if (op == "BRZNEG") {   // branch if acc <= 0  (zero OR negative)
                if (acc <= 0) { ip = get_label(arg, instr.line_no); continue; }
                ip++; continue;
            }
            if (op == "BRPOS") {    // branch if acc > 0
                if (acc > 0)  { ip = get_label(arg, instr.line_no); continue; }
                ip++; continue;
            }
            if (op == "BRNEG") {    // branch if acc < 0
                if (acc < 0)  { ip = get_label(arg, instr.line_no); continue; }
                ip++; continue;
            }
            if (op == "BRZERO") {   // branch if acc == 0
                if (acc == 0) { ip = get_label(arg, instr.line_no); continue; }
                ip++; continue;
            }

            // ── No-op / Stop ──────────────────────────────────────────────
            if (op == "NOOP") {
                ip++; continue;
            }
            if (op == "STOP") {
                return;   // clean halt
            }

            fatal("Unknown instruction: " + op, instr.line_no);
        }
    }

private:
    std::vector<Instruction>          instructions;
    std::unordered_map<std::string, int> variables;   // named variables
    std::unordered_map<std::string, int> labels;      // label name -> instruction index
    std::vector<int>                  data_stack;

    // ── Program loader ────────────────────────────────────────────────────
    void load_program(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "asmb: cannot open file: " << filename << "\n";
            std::exit(1);
        }

        std::string line;
        int line_no = 0;

        while (std::getline(file, line)) {
            line_no++;
            // strip CR (Windows line endings)
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            // trim leading whitespace
            size_t first = line.find_first_not_of(" \t");
            if (first == std::string::npos) continue; // blank line
            line = line.substr(first);

            // ── Label definition: "L0: NOOP" ─────────────────────────────
            size_t colon_pos = line.find(':');
            if (colon_pos != std::string::npos) {
                std::string label_name = line.substr(0, colon_pos);
                // record the instruction index this label points to
                labels[label_name] = (int)instructions.size();
                // the rest is always "NOOP" — add it as an instruction
                Instruction instr;
                instr.op      = "NOOP";
                instr.arg     = "";
                instr.line_no = line_no;
                instructions.push_back(instr);
                continue;
            }

            std::istringstream iss(line);
            std::string tok1, tok2;
            iss >> tok1;
            iss >> tok2;   // may be empty

            // ── Variable declaration at end of file: "T0 0" ───────────────
            //    A variable declaration starts with a token that is NOT a
            //    known opcode and is followed by an integer.
            if (!is_opcode(tok1) && !tok2.empty() && is_integer(tok2)) {
                variables[tok1] = std::stoi(tok2);
                continue;
            }

            // ── Regular instruction ───────────────────────────────────────
            Instruction instr;
            instr.op      = tok1;
            instr.arg     = tok2;
            instr.line_no = line_no;
            instructions.push_back(instr);
        }
    }

    // ── Helpers ───────────────────────────────────────────────────────────
    static bool is_opcode(const std::string& s) {
        static const std::vector<std::string> ops = {
            "PUSH","POP","LOAD","STORE","STACKW","STACKR",
            "ADD","SUB","MULT","DIV","WRITE","READ",
            "BR","BRZPOS","BRZNEG","BRPOS","BRNEG","BRZERO",
            "NOOP","STOP"
        };
        return std::find(ops.begin(), ops.end(), s) != ops.end();
    }

    int get_var(const std::string& name, int line_no) {
        auto it = variables.find(name);
        if (it == variables.end())
            fatal("Undefined variable: " + name, line_no);
        return it->second;
    }

    void set_var(const std::string& name, int value, int line_no) {
        auto it = variables.find(name);
        if (it == variables.end())
            fatal("Undefined variable: " + name, line_no);
        it->second = value;
    }

    int get_label(const std::string& name, int line_no) {
        auto it = labels.find(name);
        if (it == labels.end())
            fatal("Undefined label: " + name, line_no);
        return it->second;
    }

    static void fatal(const std::string& msg, int line_no) {
        std::cerr << "asmb runtime error (line " << line_no << "): " << msg << "\n";
        std::exit(1);
    }
};

// ─── Entry point ─────────────────────────────────────────────────────────────

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: asmb <file.asm>\n";
        return 1;
    }
    Interpreter vm(argv[1]);
    vm.run();
    return 0;
}
