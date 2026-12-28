/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A machine that does what the processor of the watch does, instruction by instruction, and counts its cycles. It knows
// the instructions that the compiler uses for the drawing, and stops at any other. count.py builds it and calls it:
//
//   machine <program.elf> <its instructions, from objdump> <names of the functions done here> <pictures from here on
//   count> <numbers>...
//
// What it does not know: waiting for the flash and for the slow memory, what one core takes from the other, and how
// long a division takes (Divide below is a guess). A count is a count, and only a watch says how long it takes.
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace {

// Cycles until the next instruction can use a result, and what else costs more than one.
constexpr int Load = 2, Multiply = 2, Float = 4, Divide = 13;
constexpr int Jump   = 2;   // More, for a branch that is taken, a call and a return.
constexpr int Window = 20;  // Eight registers go to the stack or come back, when calls lie too deep in each other.

constexpr uint32_t Code = 0x42000000, Slow = 0x3C000000, SlowRoom = 0x3C200000, Fast = 0x3FC88000, FastEnd = 0x3FD00000;
constexpr uint32_t Hooks = 0x43000000, Stop = 0x4FFFFFF0;

[[noreturn]] void stop(const std::string& why)
{
    std::fprintf(stderr, "machine: %s\n", why.c_str());
    std::exit(1);
}

class Memory {
public:
    uint8_t* at(uint32_t address)
    {
        if (address - Fast < FastEnd - Fast) return &_fast[address - Fast];
        if (address - Slow < _slow.size()) return &_slow[address - Slow];
        if (address - Code < _code.size()) return &_code[address - Code];
        char text[64];
        std::snprintf(text, sizeof text, "no memory at %08x", address);
        stop(text);
    }
    template <typename T>
    T get(uint32_t address)
    {
        T value;
        std::memcpy(&value, at(address), sizeof value);
        return value;
    }
    template <typename T>
    void put(uint32_t address, T value)
    {
        std::memcpy(at(address), &value, sizeof value);
    }

private:
    std::vector<uint8_t> _fast = std::vector<uint8_t>(FastEnd - Fast), _slow = std::vector<uint8_t>(8 << 20),
                         _code = std::vector<uint8_t>(1 << 20);
};

// clang-format off
#define INSTRUCTIONS(X) \
    X(abs) X(abs_s) X(add) X(add_s) X(addi) X(addmi) X(addx2) X(addx4) X(addx8) X(and) X(ball) X(bany) X(bbc) X(bbci) X(bbs) X(bbsi) X(beq) \
    X(beqi) X(beqz) X(bf) X(bge) X(bgei) X(bgeu) X(bgeui) X(bgez) X(blt) X(blti) X(bltu) X(bltui) X(bltz) X(bnall) X(bne) \
    X(bnei) X(bnez) X(bnone) X(bt) X(call8) X(callx8) X(entry) X(extui) X(float_s) X(isync) X(j) X(jx) X(l16si) X(l16ui) \
    X(l32i) X(l32r) X(l8ui) X(loop) X(loopgtz) X(loopnez) X(lsi) X(madd_s) X(max) X(maxu) X(memw) X(min) X(minu) X(mov) \
    X(mov_s) X(moveqz) X(moveqz_s) X(movf) X(movf_s) X(movgez) X(movgez_s) X(movi) X(movltz) X(movltz_s) X(movnez) \
    X(movnez_s) X(movt) X(movt_s) X(msub_s) X(mul16s) X(mul16u) X(mul_s) X(mula_aa_ll) X(mull) X(mulsh) X(muluh) X(neg) \
    X(neg_s) X(nop) X(nsa) X(nsau) X(oeq_s) X(ole_s) X(olt_s) X(or) X(quos) X(quou) X(rems) X(remu) X(retw) X(rfr) X(rsr_acclo) \
    X(rsr_lbeg) X(rsr_lcount) X(rsr_lend) X(s16i) X(s32i) X(s8i) X(salt) X(saltu) X(sext) X(sll) X(slli) X(sra) X(srai) \
    X(src) X(srl) X(srli) X(ssa8b) X(ssa8l) X(ssai) X(ssi) X(ssl) X(ssr) X(sub) X(sub_s) X(subx2) X(subx4) X(subx8) X(trunc_s) X(ueq_s) \
    X(ufloat_s) X(ule_s) X(ult_s) X(utrunc_s) X(wfr) X(wsr_acclo) X(wsr_lbeg) X(wsr_lcount) X(wsr_lend) X(xor)
#define NAME(name) I_##name,
enum Instruction : uint8_t { INSTRUCTIONS(NAME) I_count };
#undef NAME
#define NAME(name) #name,
constexpr const char* Names[] = {INSTRUCTIONS(NAME)};
#undef NAME
// clang-format on

struct Step {
    Instruction what = I_count;
    uint8_t bytes    = 0;
    char kinds[4]    = {};  // Of its operands: a, f and b are registers, and i is a number.
    int32_t value[4] = {};
    int function     = 0;
    int line         = 0;  // In the file of the instructions.
    uint64_t times = 0, cycles = 0;
};

class Machine {
public:
    Machine(const char* elf, const char* listing, const char* hooks)
    {
        load(elf);
        read(listing);
        std::istringstream names(hooks);
        for (std::string name; std::getline(names, name, ',');) _hooks.push_back(name);
    }
    std::vector<int> given;
    std::vector<std::string> parts;
    int from = 0;

    void run(uint32_t begin)
    {
        _pc           = begin;
        _a[_base + 1] = FastEnd - 64;
        _a[_base]     = Stop;
        _calls        = {0};
        while (_pc != Stop) step();
    }
    uint32_t main() const
    {
        return _main;
    }
    void tell(const char* listing, const char* out)
    {
        if (_counted.empty()) stop("no picture was drawn: the pack in the firmware is not the one that is asked for");
        const double pictures = std::max<double>(double(_counted.size()), 1.0);
        std::printf("%d pictures, their pixels %016llx\n", int(_counted.size()), (unsigned long long)(_pixels));
        std::printf(
            "thousands of cycles for a picture, both halves together, and in ms at 240 MHz: the mean, and the "
            "heaviest\n");
        std::size_t most = 0;
        const auto sum   = [&](std::size_t i) {
            double all = 0;
            for (const uint32_t part : _counted[i]) all += part;
            return all;
        };
        for (std::size_t i = 0; i < _counted.size(); ++i)
            if (sum(i) > sum(most)) most = i;
        for (std::size_t part = 0; part < parts.size() && !_counted.empty(); ++part) {
            double all = 0;
            for (const auto& picture : _counted) all += picture[part];
            const double mean = all / pictures, heavy = _counted[most][part];
            std::printf("  %-10s %8.1f %6.2f ms   %8.1f %6.2f ms\n", parts[part].c_str(), mean / 1e3, mean / 240e3,
                        heavy / 1e3, heavy / 240e3);
        }
        std::vector<uint64_t> of(_functions.size());
        for (const Step& step : _steps) of[step.function] += step.cycles;
        std::vector<int> order(of.size());
        for (std::size_t i = 0; i < of.size(); ++i) order[i] = int(i);
        std::sort(order.begin(), order.end(), [&](int a, int b) { return of[a] > of[b]; });
        std::printf("the functions with the most of it, each without those that it calls\n");
        for (int i = 0; i < 14 && i < int(order.size()); ++i)
            std::printf("  %8.1f  %s\n", of[order[i]] / pictures / 1e3, _functions[order[i]].c_str());
        for (const auto& [name, count] : _called) std::printf("  %8.1f calls of %s\n", count / pictures, name.c_str());
        if (!out) return;
        // The instructions with how often each was done in a picture, and its cycles.
        std::vector<const Step*> at;
        for (const Step& step : _steps) {
            if (step.what == I_count) continue;
            if (int(at.size()) <= step.line) at.resize(step.line + 1);
            at[step.line] = &step;
        }
        std::ifstream in(listing);
        std::ofstream file(out);
        std::string text;
        for (int line = 0; std::getline(in, text); ++line) {
            char numbers[40] = "                  ";
            if (line < int(at.size()) && at[line])
                std::snprintf(numbers, sizeof numbers, "%8.0f %8.0f ", at[line]->times / pictures,
                              at[line]->cycles / pictures);
            file << numbers << text << "\n";
        }
    }

private:
    Memory _memory;
    std::vector<Step> _steps = std::vector<Step>(1 << 20);  // By the place of their first byte.
    std::vector<std::string> _functions{"?"}, _hooks;
    std::map<std::string, double> _called;
    std::vector<std::vector<uint32_t>> _counted;
    uint32_t _main = 0, _pc = 0, _slow_next = SlowRoom, _fast_next = Fast;
    // The registers of all calls in one row: a call goes on by some places. The chip has room for 64 of them.
    std::vector<uint32_t> _a    = std::vector<uint32_t>(1 << 16);
    std::vector<uint64_t> _when = std::vector<uint64_t>(1 << 16);  // From this cycle on a result can be used.
    std::vector<int> _calls;
    int _base = 0, _ahead = 0, _held = 0;
    float _f[16]         = {};
    uint64_t _f_when[16] = {};
    bool _b[16]          = {};
    uint32_t _begin = 0, _end = 0, _count = 0, _shift = 0;
    int64_t _sum     = 0;
    uint64_t _cycle  = 0;
    uint64_t _pixels = 0xCBF29CE484222325u;
    int _picture     = 0;

    void load(const char* elf)
    {
        std::ifstream file(elf, std::ios::binary);
        std::string all((std::istreambuf_iterator<char>(file)), {});
        const auto word = [&](std::size_t at) {
            uint32_t w;
            std::memcpy(&w, &all.at(at), 4);
            return w;
        };
        if (all.size() < 52 || word(0) != 0x464C457F) stop("no program");
        _main                = word(24);
        const uint32_t from_ = word(28);
        const int count      = word(44) & 0xFFFF;
        for (int i = 0; i < count; ++i) {
            const std::size_t at = from_ + 32 * i;
            if (word(at) == 1 && word(at + 16) > 0)
                std::memcpy(_memory.at(word(at + 8)), &all.at(word(at + 4)), word(at + 16));
        }
    }
    void read(const char* listing)
    {
        std::map<std::string, Instruction> known;
        for (int i = 0; i < I_count; ++i) known[Names[i]] = Instruction(i);
        std::ifstream file(listing);
        std::string text;
        for (int line = 0; std::getline(file, text); ++line) {
            if (text.size() > 11 && text[8] == ' ' && text[9] == '<') {
                _functions.push_back(text.substr(10, text.rfind('>') - 10));
                continue;
            }
            std::vector<std::string> cells;
            std::istringstream row(text);
            for (std::string cell; std::getline(row, cell, '\t');) cells.push_back(cell);
            if (cells.size() < 3) continue;
            Step step;
            const uint32_t address = uint32_t(std::stoul(cells[0], nullptr, 16));
            step.bytes = uint8_t(std::count_if(cells[1].begin(), cells[1].end(), [](char c) { return c != ' '; }) / 2);
            step.function    = int(_functions.size()) - 1;
            step.line        = line;
            std::string name = cells[2];
            while (!name.empty() && name.back() == ' ') name.pop_back();
            if (name.size() > 2 && name.ends_with(".n")) name.resize(name.size() - 2);
            std::replace(name.begin(), name.end(), '.', '_');
            const auto found = known.find(name);
            if (found == known.end()) continue;  // Data between the functions, or one that stops the machine later.
            step.what = found->second;
            if (cells.size() > 3) {
                std::istringstream operands(cells[3].substr(0, cells[3].find('<')));
                int i = 0;
                for (std::string one; std::getline(operands, one, ',') && i < 4; ++i) {
                    one.erase(0, one.find_first_not_of(' '));
                    const bool reg   = (one[0] == 'a' || one[0] == 'f' || one[0] == 'b') && one.size() <= 3 &&
                                       one.size() > 1 && one[1] >= '0' && one[1] <= '9' &&
                                       cells[3].find('<') == std::string::npos;
                    const bool first = (one[0] == 'a' || one[0] == 'f' || one[0] == 'b') && one.size() <= 4;
                    if (reg || (first && one.size() < 5)) {
                        step.kinds[i] = one[0], step.value[i] = std::atoi(one.c_str() + 1);
                    } else {
                        // An address has no 0x before it.
                        const bool address_ = one.size() >= 8 && one.find("0x") == std::string::npos && one[0] != '-';
                        step.kinds[i] = 'i', step.value[i] = int32_t(std::stoll(one, nullptr, address_ ? 16 : 0));
                    }
                }
            }
            _steps.at(address - Code) = step;
        }
    }

    // One of the functions that nobody runs here: the machine does its work at once, and the cycles are a guess.
    void hook(int number)
    {
        const std::string& name = _hooks.at(number);
        uint32_t* const a       = &_a[_base + _ahead + 2];
        const auto f            = [&](int i) { return std::bit_cast<float>(a[i]); };
        const auto give = [&](float value, int cycles) { a[0] = std::bit_cast<uint32_t>(value), _cycle += cycles; };
        if (name == "memcpy" || name == "memmove") {
            std::vector<uint8_t> bytes(a[2]);
            for (uint32_t i = 0; i < a[2]; ++i) bytes[i] = *_memory.at(a[1] + i);
            for (uint32_t i = 0; i < a[2]; ++i) *_memory.at(a[0] + i) = bytes[i];
            _cycle += 20 + a[2] / 2;
        } else if (name == "memset") {
            for (uint32_t i = 0; i < a[2]; ++i) *_memory.at(a[0] + i) = uint8_t(a[1]);
            _cycle += 24 + a[2] / 4;
        } else if (name == "memcmp") {
            int less = 0;
            for (uint32_t i = 0; i < a[2] && less == 0; ++i)
                less = int(*_memory.at(a[0] + i)) - int(*_memory.at(a[1] + i));
            a[0] = uint32_t(less), _cycle += 20 + 2 * a[2];
        } else if (name == "memchr") {
            uint32_t at = 0;
            while (at < a[2] && *_memory.at(a[0] + at) != uint8_t(a[1])) ++at;
            _cycle += 20 + 2 * at;
            a[0] = at < a[2] ? a[0] + at : 0;
        } else if (name == "strlen") {
            uint32_t length = 0;
            while (*_memory.at(a[0] + length) != 0) ++length;
            a[0] = length;
        } else if (name == "__divsf3")
            give(f(0) / f(1), 55);
        else if (name == "sqrtf")
            give(std::sqrt(f(0)), 60);
        else if (name == "sinf")
            give(std::sin(f(0)), 150);
        else if (name == "cosf")
            give(std::cos(f(0)), 150);
        else if (name == "atan2f")
            give(std::atan2(f(0), f(1)), 300);
        else if (name == "hypotf")
            give(std::hypot(f(0), f(1)), 150);
        else if (name == "expf")
            give(std::exp(f(0)), 200);
        else if (name == "exp2f")
            give(std::exp2(f(0)), 200);
        else if (name == "logf")
            give(std::log(f(0)), 200);
        else if (name == "fmodf")
            give(std::fmod(f(0), f(1)), 100);
        else if (name == "remainderf")
            give(std::remainder(f(0), f(1)), 100);
        else if (name == "ceilf")
            give(std::ceil(f(0)), 30);
        else if (name == "floorf")
            give(std::floor(f(0)), 30);
        else if (name == "roundf")
            give(std::round(f(0)), 30);
        else if (name == "powf")
            give(std::pow(f(0), f(1)), 400);
        else if (name == "lroundf")
            a[0] = uint32_t(std::lround(f(0))), _cycle += 30;
        else if (name == "esp_timer_get_time")
            a[0] = uint32_t(_cycle), a[1] = uint32_t(_cycle >> 32);
        else if (name == "sim_given")
            a[0] = uint32_t(given.at(a[0]));
        else if (name == "sim_room" || name == "_Znwj") {
            uint32_t& next       = name == "_Znwj" || a[1] ? _slow_next : _fast_next;
            const uint32_t bytes = (a[0] + 15) & ~15u;
            a[0]                 = next, next += bytes;
            if (_fast_next > FastEnd - (32 << 10)) stop("the fast memory is full");
        } else if (name == "sim_drawn") {
            for (uint32_t i = 0; i < 2 * a[1]; ++i) _pixels = (_pixels ^ *_memory.at(a[0] + i)) * 0x100000001B3u;
        } else if (name == "sim_picture") {
            std::vector<uint32_t> times(a[1]);
            for (uint32_t i = 0; i < a[1]; ++i) times[i] = _memory.get<uint32_t>(a[0] + 4 * i);
            if (a[2]) _counted.push_back(times);
            ++_picture;
            return;
        } else
            stop("nobody knows " + name);
        if (_picture >= from) _called[name] += 1;
    }

    void step()
    {
        if (_pc - Hooks < 0x10000) {
            hook(int(_pc - Hooks) / 16);
            _pc = _a[_base + _ahead];
            _cycle += 2 + Jump;
            return;
        }
        if (_pc - Code >= _steps.size()) stop("the program is lost");
        Step& s = _steps[_pc - Code];
        if (s.what == I_count) {
            char text[80];
            std::snprintf(text, sizeof text, "an instruction that it does not know at %08x, in ", _pc);
            stop(text + _functions[s.function]);
        }
        const uint64_t before = _cycle;
        uint32_t* const a     = &_a[_base];
        uint64_t* const when  = &_when[_base];
        const int32_t* v      = s.value;
        const int d = v[0], x = v[1], y = v[2];
        uint32_t next = _pc + s.bytes;
        bool jumps    = false;
        // It waits for what it needs. What a store needs, and what a multiplication adds to, is read first of all.
        const bool stores = s.what == I_s32i || s.what == I_s16i || s.what == I_s8i || s.what == I_ssi;
        const bool target = !stores && !(s.what >= I_ball && s.what <= I_bt) && s.what != I_entry && s.what != I_loop &&
                            s.what != I_loopgtz && s.what != I_loopnez && s.what != I_callx8 && s.what != I_jx &&
                            s.what != I_ssl && s.what != I_ssr && s.what != I_ssa8b && s.what != I_ssa8l &&
                            s.what != I_mula_aa_ll && s.what != I_madd_s && s.what != I_msub_s &&
                            !(s.what >= I_wsr_acclo && s.what <= I_wsr_lend);
        for (int i = target ? 1 : 0; i < 4; ++i) {
            if (s.kinds[i] == 'a') _cycle = std::max(_cycle, when[v[i]]);
            if (s.kinds[i] == 'f') _cycle = std::max(_cycle, _f_when[v[i]]);
        }
        ++_cycle;
        const auto set  = [&](uint32_t value, int latency = 1) { a[d] = value, when[d] = _cycle + latency - 1; };
        const auto fset = [&](float value, int latency = Float) { _f[d] = value, _f_when[d] = _cycle + latency - 1; };
        const auto to   = [&](bool taken, int32_t where) {
            if (taken) next = uint32_t(where), jumps = true, _cycle += Jump;
        };
        const auto i32  = [&](int r) { return int32_t(a[r]); };
        const auto call = [&](uint32_t where, int by) {
            a[by]  = next;
            _ahead = by;
            to(true, int32_t(where));
        };
        const auto loop = [&](uint32_t count, bool skip) {
            _begin = next, _end = uint32_t(v[1]), _count = count - 1;
            if (skip) next = _end, jumps = true, _cycle += Jump;
        };
        // clang-format off
        switch (s.what) {
            case I_abs: set(uint32_t(std::abs(i32(x)))); break;
            case I_add: set(a[x] + a[y]); break;
            case I_addi: case I_addmi: set(a[x] + uint32_t(y)); break;
            case I_addx2: set(a[x] * 2 + a[y]); break;
            case I_addx4: set(a[x] * 4 + a[y]); break;
            case I_addx8: set(a[x] * 8 + a[y]); break;
            case I_sub: set(a[x] - a[y]); break;
            case I_subx2: set(a[x] * 2 - a[y]); break;
            case I_subx4: set(a[x] * 4 - a[y]); break;
            case I_subx8: set(a[x] * 8 - a[y]); break;
            case I_and: set(a[x] & a[y]); break;
            case I_or: set(a[x] | a[y]); break;
            case I_xor: set(a[x] ^ a[y]); break;
            case I_neg: set(0u - a[x]); break;
            case I_min: set(uint32_t(std::min(i32(x), i32(y)))); break;
            case I_max: set(uint32_t(std::max(i32(x), i32(y)))); break;
            case I_minu: set(std::min(a[x], a[y])); break;
            case I_maxu: set(std::max(a[x], a[y])); break;
            case I_salt: set(i32(x) < i32(y)); break;
            case I_saltu: set(a[x] < a[y]); break;
            case I_sext: set(uint32_t(int32_t(a[x] << (31 - y)) >> (31 - y))); break;
            case I_nsa: set(uint32_t(std::countl_zero(i32(x) < 0 ? ~a[x] : a[x]) - 1)); break;
            case I_nsau: set(uint32_t(std::countl_zero(a[x]))); break;
            case I_extui: set(a[x] >> y & ((1u << v[3]) - 1)); break;
            case I_slli: set(a[x] << y); break;
            case I_srli: set(a[x] >> y); break;
            case I_srai: set(uint32_t(i32(x) >> y)); break;
            case I_ssl: _shift = 32 - (a[d] & 31); break;
            case I_ssr: _shift = a[d] & 31; break;
            case I_ssa8b: _shift = 32 - 8 * (a[d] & 3); break;
            case I_ssa8l: _shift = 8 * (a[d] & 3); break;
            case I_ssai: _shift = uint32_t(d); break;
            case I_sll: set(uint32_t(uint64_t(a[x]) << (32 - _shift))); break;
            case I_srl: set(uint32_t(uint64_t(a[x]) >> _shift)); break;
            case I_sra: set(uint32_t(int64_t(i32(x)) >> _shift)); break;
            case I_src: set(uint32_t((uint64_t(a[x]) << 32 | a[y]) >> _shift)); break;
            case I_mov: set(a[x]); break;
            case I_movi: set(uint32_t(x)); break;
            case I_moveqz: if (a[y] == 0) set(a[x]); break;
            case I_movnez: if (a[y] != 0) set(a[x]); break;
            case I_movltz: if (i32(y) < 0) set(a[x]); break;
            case I_movgez: if (i32(y) >= 0) set(a[x]); break;
            case I_movf: if (!_b[y]) set(a[x]); break;
            case I_movt: if (_b[y]) set(a[x]); break;
            case I_mull: set(a[x] * a[y], Multiply); break;
            case I_mul16u: set((a[x] & 0xFFFF) * (a[y] & 0xFFFF), Multiply); break;
            case I_mul16s: set(uint32_t(int32_t(int16_t(a[x])) * int16_t(a[y])), Multiply); break;
            case I_muluh: set(uint32_t(uint64_t(a[x]) * a[y] >> 32), Multiply); break;
            case I_mulsh: set(uint32_t(int64_t(i32(x)) * i32(y) >> 32), Multiply); break;
            case I_quos:
            case I_rems: {
                if (a[y] == 0) stop("a division by zero");
                const int64_t one = i32(x), two = i32(y);
                set(uint32_t(s.what == I_quos ? one / two : one % two)), _cycle += Divide - 1, when[d] = _cycle;
                break;
            }
            case I_quou:
            case I_remu:
                if (a[y] == 0) stop("a division by zero");
                set(s.what == I_quou ? a[x] / a[y] : a[x] % a[y]), _cycle += Divide - 1, when[d] = _cycle;
                break;
            case I_mula_aa_ll: _sum += int32_t(int16_t(a[d])) * int16_t(a[x]); break;
            case I_wsr_acclo: _sum = i32(d); break;
            case I_rsr_acclo: set(uint32_t(_sum)); break;
            case I_rsr_lbeg: set(_begin); break;
            case I_rsr_lend: set(_end); break;
            case I_rsr_lcount: set(_count); break;
            case I_wsr_lbeg: _begin = a[d]; break;
            case I_wsr_lend: _end = a[d]; break;
            case I_wsr_lcount: _count = a[d]; break;
            case I_l32r: set(_memory.get<uint32_t>(uint32_t(x)), Load); break;
            case I_l32i: set(_memory.get<uint32_t>(a[x] + uint32_t(y)), Load); break;
            case I_l16ui: set(_memory.get<uint16_t>(a[x] + uint32_t(y)), Load); break;
            case I_l16si: set(uint32_t(int32_t(_memory.get<int16_t>(a[x] + uint32_t(y)))), Load); break;
            case I_l8ui: set(_memory.get<uint8_t>(a[x] + uint32_t(y)), Load); break;
            case I_s32i: _memory.put(a[x] + uint32_t(y), a[d]); break;
            case I_s16i: _memory.put(a[x] + uint32_t(y), uint16_t(a[d])); break;
            case I_s8i: _memory.put(a[x] + uint32_t(y), uint8_t(a[d])); break;
            case I_lsi: fset(_memory.get<float>(a[x] + uint32_t(y)), Load); break;
            case I_ssi: _memory.put(a[x] + uint32_t(y), _f[d]); break;
            case I_j: to(true, d); break;
            case I_jx: to(true, i32(d)); break;
            case I_beq: to(a[d] == a[x], y); break;
            case I_bne: to(a[d] != a[x], y); break;
            case I_blt: to(i32(d) < i32(x), y); break;
            case I_bge: to(i32(d) >= i32(x), y); break;
            case I_bltu: to(a[d] < a[x], y); break;
            case I_bgeu: to(a[d] >= a[x], y); break;
            case I_beqi: to(i32(d) == x, y); break;
            case I_bnei: to(i32(d) != x, y); break;
            case I_blti: to(i32(d) < x, y); break;
            case I_bgei: to(i32(d) >= x, y); break;
            case I_bltui: to(a[d] < uint32_t(x), y); break;
            case I_bgeui: to(a[d] >= uint32_t(x), y); break;
            case I_beqz: to(a[d] == 0, x); break;
            case I_bnez: to(a[d] != 0, x); break;
            case I_bltz: to(i32(d) < 0, x); break;
            case I_bgez: to(i32(d) >= 0, x); break;
            case I_bany: to((a[d] & a[x]) != 0, y); break;
            case I_bnone: to((a[d] & a[x]) == 0, y); break;
            case I_ball: to((~a[d] & a[x]) == 0, y); break;
            case I_bnall: to((~a[d] & a[x]) != 0, y); break;
            case I_bbc: to((a[d] >> (a[x] & 31) & 1) == 0, y); break;
            case I_bbs: to((a[d] >> (a[x] & 31) & 1) != 0, y); break;
            case I_bbci: to((a[d] >> x & 1) == 0, y); break;
            case I_bbsi: to((a[d] >> x & 1) != 0, y); break;
            case I_bf: to(!_b[d], x); break;
            case I_bt: to(_b[d], x); break;
            case I_loop: loop(a[d], false); break;
            case I_loopnez: loop(a[d], a[d] == 0); break;
            case I_loopgtz: loop(a[d], i32(d) <= 0); break;
            case I_call8: call(uint32_t(d), 8); break;
            case I_callx8: call(a[d], 8); break;
            case I_entry:
                a[_ahead + 1] = a[1] - uint32_t(x);
                _base += _ahead;
                _calls.push_back(_ahead);
                if (int(_calls.size()) - _held > 7) ++_held, _cycle += Window;
                break;
            case I_retw:
                next = a[0];
                _base -= _calls.back();
                _calls.pop_back();
                if (int(_calls.size()) <= _held && _held > 0) _held = int(_calls.size()) - 1, _cycle += Window;
                jumps = true, _cycle += Jump;
                break;
            case I_nop: case I_isync: case I_memw: break;
            case I_add_s: fset(_f[x] + _f[y]); break;
            case I_sub_s: fset(_f[x] - _f[y]); break;
            case I_mul_s: fset(_f[x] * _f[y]); break;
            case I_madd_s: fset(std::fma(_f[x], _f[y], _f[d])); break;
            case I_msub_s: fset(std::fma(-_f[x], _f[y], _f[d])); break;
            case I_abs_s: fset(std::fabs(_f[x]), 1); break;
            case I_neg_s: fset(-_f[x], 1); break;
            case I_mov_s: fset(_f[x], 1); break;
            case I_moveqz_s: if (a[y] == 0) fset(_f[x], 1); break;
            case I_movnez_s: if (a[y] != 0) fset(_f[x], 1); break;
            case I_movltz_s: if (i32(y) < 0) fset(_f[x], 1); break;
            case I_movgez_s: if (i32(y) >= 0) fset(_f[x], 1); break;
            case I_movf_s: if (!_b[y]) fset(_f[x], 1); break;
            case I_movt_s: if (_b[y]) fset(_f[x], 1); break;
            case I_oeq_s: _b[d] = _f[x] == _f[y]; break;
            case I_olt_s: _b[d] = _f[x] < _f[y]; break;
            case I_ole_s: _b[d] = _f[x] <= _f[y]; break;
            case I_ueq_s: _b[d] = !(_f[x] < _f[y]) && !(_f[x] > _f[y]); break;
            case I_ult_s: _b[d] = !(_f[x] >= _f[y]); break;
            case I_ule_s: _b[d] = !(_f[x] > _f[y]); break;
            case I_float_s: fset(std::ldexp(float(i32(x)), -y)); break;
            case I_ufloat_s: fset(std::ldexp(float(a[x]), -y)); break;
            case I_trunc_s: set(whole(std::ldexp(_f[x], y), false), Float); break;
            case I_utrunc_s: set(whole(std::ldexp(_f[x], y), true), Float); break;
            case I_rfr: set(std::bit_cast<uint32_t>(_f[x])); break;
            case I_wfr: fset(std::bit_cast<float>(a[x]), 1); break;
            case I_count: break;
        }
        // clang-format on
        if (!jumps && next == _end && _count != 0) next = _begin, --_count;
        if (_picture >= from) ++s.times, s.cycles += _cycle - before;
        _pc = next;
    }
    static uint32_t whole(float value, bool positive)
    {
        if (std::isnan(value)) return 0x7FFFFFFF;
        if (positive && value >= 0.0f) return value >= 4294967296.0f ? 0xFFFFFFFFu : uint32_t(value);
        return value >= 2147483648.0f ? 0x7FFFFFFFu : value <= -2147483648.0f ? 0x80000000u : uint32_t(int32_t(value));
    }
};

}  // namespace

int main(int count, char** words)
{
    if (count < 7) stop("see count.py");
    Machine machine(words[1], words[2], words[3]);
    machine.from  = std::atoi(words[4]);
    machine.parts = {"figure", "pose", "iris", "outlines", "sort", "fill", "edges", "lay", "lids", "halo", "spin"};
    for (int i = 6; i < count; ++i) machine.given.push_back(std::atoi(words[i]));
    machine.run(machine.main());
    machine.tell(words[2], words[5]);
    return 0;
}
