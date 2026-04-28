#include <vector>
#include <unordered_map>
#include <utility>
#include <numeric>
#include <string>
#include <sstream>
#include <cstdio>
#include <iostream>
#include <fstream>

struct MovRecipe { size_t cost, ptr; int disp; };
struct GliRecipe { size_t cost, ptr; int disp; int gdisp, gph; bool gflip; };
struct RecipeStore {
    std::vector<std::vector<int>> salvos;
    std::vector<MovRecipe> moves;
    std::vector<GliRecipe> emits;

    void load_recipes(std::istream& is) {
        while (is.peek() != EOF) {
            salvos.emplace_back();
            is.get();
            while (true) {
                int timing = 0;
                char next;
                while (true) {
                    next = is.get();
                    if ('0' <= next && next <= '9') timing = 10 * timing + next - '0';
                    else break;
                }
                salvos.back().push_back(timing);
                if (next == ']') break;
                else if (next == ',') is >> std::ws;
            }
            is >> std::ws;
            std::string op;
            std::getline(is, op);
            int disp, gdisp; char gp, gf, ef;
            if (std::sscanf(op.c_str(), "%cmove%d", &ef, &disp) == 2) {
                moves.push_back({salvos.back().size()-1, salvos.size()-1, disp});
            }
            if (std::sscanf(op.c_str(), "%d%c%c %cmove%d", &gdisp, &gf, &gp, &ef, &disp) == 5) {
                emits.push_back({salvos.back().size()-1, salvos.size()-1, disp, gdisp, gp == 'O', gf == 'x'});
            }
        }
    }

    std::vector<std::vector<int>> mov_levels;
    std::unordered_map<int, std::vector<MovRecipe>> mov_table;
    struct {
        std::vector<size_t> map;
        size_t idx(int key) const { return key>=0 ? 2*key : -1-2*key; }
        void insert(int key, size_t val) {
            if (idx(key) >= map.size())
                map.resize(idx(key)+1, SIZE_MAX);
            map[idx(key)] = val;
        }
        size_t operator[](int key) const { return map[idx(key)]; }
        bool has(int key) const { return idx(key) < map.size() && map[idx(key)] != SIZE_MAX; }
    } mov_costs;
    size_t move_cost(int disp) {
        while (!mov_costs.has(disp)) {
            size_t depth = mov_levels.size();
            mov_levels.emplace_back();
            for (const MovRecipe& mov : moves) {
                if (mov.cost > depth) continue;
                for (int pos : mov_levels[depth - mov.cost]) {
                    int newpos = mov.disp + pos;
                    if (mov_table.find(newpos) != mov_table.end()) continue;
                    mov_table[newpos] = mov_table[pos];
                    mov_table[newpos].push_back(mov);
                    mov_levels.back().push_back(newpos);
                    mov_costs.insert(newpos, mov.cost+mov_costs[pos]);
                }
            }
        }
        return mov_costs[disp];
    }

    std::vector<GliRecipe> search_internal(const std::vector<int>& lanes, int flip) {
        struct Partial { int disp; size_t cost; std::vector<GliRecipe> instrs; };
        Partial init{0, 0, {}};
        std::vector<Partial> beam; beam.push_back(init);
        for (int depth = 0; depth < lanes.size(); depth++) {
            std::vector<Partial> newbeam;
            for (const GliRecipe& op : emits) {
                size_t best_cost = SIZE_MAX; std::vector<GliRecipe> best_instrs;
                for (const Partial& pos : beam) {
                    int pos_delta = lanes[depth] - op.gdisp - pos.disp;
                    int flip_delta = (int)op.gflip ^ pos.disp ^ flip;
                    if ((pos_delta + flip_delta) % 2) continue;
                    size_t cost = move_cost(pos_delta);
                    if (pos.cost + op.cost + cost < best_cost) {
                        best_cost = pos.cost + op.cost + cost;
                        best_instrs = pos.instrs;
                        best_instrs.push_back(op);
                    }
                }
                if (best_cost == SIZE_MAX) continue;
                newbeam.push_back({lanes[depth] - op.gdisp + op.disp, best_cost, best_instrs});
            }
            beam = newbeam;
        }
        size_t best_cost = SIZE_MAX; std::vector<GliRecipe> best_instrs;
        for (const Partial& res : beam) {
            if (res.cost < best_cost) {
                best_cost = res.cost;
                best_instrs = res.instrs;
            }
        }
        if (best_cost == SIZE_MAX) {
            std::cout << "no solution" << std::endl;
        }
        return best_instrs;
    }
public:
    RecipeStore(const std::string& infile) {
        std::ifstream is(infile);
        load_recipes(is);
        mov_levels.emplace_back(); mov_levels.back().push_back(0);
        mov_table[0] = std::vector<MovRecipe>();
        mov_costs.insert(0, 0);
    }
    std::vector<int> assemble(std::istream& is, std::string offset) {
        std::vector<int> lanes, phases;
        int delta = std::stoi(offset), flip = offset.back() == '\'';
        int tmp; char tmp2;
        while (is.peek() != EOF) {
            is >> tmp;
            lanes.push_back(tmp - delta);
            if ((tmp2 = is.get()) == ':') {
                is >> tmp; is.get();
                phases.push_back(tmp);
            }
            else {
                is.get();
                phases.push_back(tmp2 == 'O');
            }
        }
        std::vector<GliRecipe> em = search_internal(lanes, flip);
        std::vector<int> output = {0};
        int pos = 0, phase = 0, depth = 0;
        for (const GliRecipe& op : em) {
            int pos_delta = lanes[depth] - op.gdisp - pos;
            std::vector<MovRecipe> path = mov_table[pos_delta];
            for (const MovRecipe& mov : path) {
                phase += std::accumulate(salvos[mov.ptr].cbegin()+1, salvos[mov.ptr].cend(), 0);
                output.insert(output.end(), salvos[mov.ptr].cbegin()+1, salvos[mov.ptr].cend());
            }
            int phase_delta = (phases[depth] - phase - op.gph) & 1;
            output.back() += phase_delta;
            phase += phase_delta;
            phase += std::accumulate(salvos[op.ptr].cbegin()+1, salvos[op.ptr].cend(), 0);
            output.insert(output.end(), salvos[op.ptr].cbegin()+1, salvos[op.ptr].cend());
            pos = lanes[depth] - op.gdisp + op.disp;
            depth++;
        }
        return output;
    }
};

int main(int argc, char* argv[]) {
    std::vector<std::string> args;
    for (int i = 0; i < argc; i++) args.emplace_back(argv[i]);
    std::string toolkit;
    std::string infile;
    std::string outfile;
    std::string start = "0";
    bool help = argc == 1;
    for (int i = 0; i < argc; i++) {
        if (args[i] == "-t") toolkit = args[++i];
        if (args[i] == "-i") infile = args[++i];
        if (args[i] == "-o") outfile = args[++i];
        if (args[i] == "-s") start = args[++i];
        if (args[i] == "-h") help = true;
    }
    if (help) {
        std::cout << "Usage: " << args[0] << " -t TOOLKIT_FILE -i INFILE [-s START_POS] [-o OUTFILE]";
        return 0;
    }
    RecipeStore rs(toolkit);
    std::ifstream is(infile);
    std::vector<int> res = rs.assemble(is, start);
    std::cout << "cost = " << (res.size() - 1) << "\n";
    if (outfile == "") {
        for (int i : res) std::cout << i << ", ";
    }
    else {
        std::ofstream os(outfile);
        for (int i : res) os << i << ",";
    }
}
