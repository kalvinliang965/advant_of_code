#include <iostream>
#include <string>
#include <sstream>
#include <cassert>
#include <vector>
#include <utility>
#include <string_view>
#include <unordered_set>
#include <unordered_map>
#include <cmath>
#include <queue>
#include <tuple>
#include <optional>



std::pair<int, std::vector<int>> parse_line(std::string line) {
	// given a - b,c, d
	std::string u_str; // a
	std::string v_str; // b,c,d

	std::stringstream ss1(line);
	std::string token;

	assert(std::getline(ss1, token, '-'));
	u_str = token;

	assert(std::getline(ss1, token, '-'));
	v_str = token;

	int u = std::stoi(u_str);
	std::vector<int> v;
	std::stringstream ss2(v_str);
	while (std::getline(ss2, token, ',')) {
	    v.push_back(std::stoi(token));
	}
	// std::cout << "u: " << u << std::endl;
	// for (size_t i = 0; i < v.size(); ++i) {
	//     std::cout << "v[" << i << "]: " << v[i] << std::endl;
	// }

	return std::make_pair(u, std::move(v));
}

int center(std::unordered_map<int, std::unordered_set<int>>& G) {
    std::vector<int> corners;
    for (auto [k, v]: G) {
        if (v.size() == 2) {
	    corners.push_back(k);
	}
    }

    size_t n = corners.size();
    assert(n == 4); // grid has 4 corner
    constexpr int TARGET_COLOR = std::pow(2, 4) - 1;

    // color of each nodes
    std::unordered_map<int, int> color;
    std::queue<int> q;

    for (size_t i = 0; i < n; ++i) {
	int corner = corners[i];
        color[corner] = (1 << i);
	q.push(corner);
    }

    int level = 0;
    int max_level = 10000;
    while (!q.empty() && level < max_level) {
	int node = q.front(); q.pop();
	// std::cout << "node: " << node << std::endl;
	// std::cout << "	color: " << color[node] << std::endl;
	if (color[node] == TARGET_COLOR)  {
	    return node;
	}
	for (auto nxt: G[node]) {
	    if (!(color[nxt] & color[node])) {
		    color[nxt] |= color[node];
		    q.push(nxt);
	    }
	}
	level += 1;
	//std::cout << "test" << std::endl;
    }
    return -1;
}
using Graph = std::unordered_map<int, std::unordered_set<int>>;
using Position = std::unordered_map<int, std::pair<int, int>>;

Position build_grid(const Graph& G) {

    int N = static_cast<int>(std::sqrt(G.size())); // N = 41
    int start = -1;

    for (const auto& [u, nbrs] : G) {
        if (nbrs.size() == 2) {
            start = u;
            break;
        }
    }

    std::vector<std::vector<int>> grid(
        N, std::vector<int>(N, -1));

    Position pos;
    std::unordered_set<int> vis;

    auto place = [&](int r, int c, int u) {
        grid[r][c] = u;
        vis.insert(u);
        pos[u] = {r, c};
    };

    auto next_node = [&](int u, bool boundary) -> int {
        for (int nxt : G.at(u)) {
            if (vis.count(nxt))
                continue;

            if (boundary && G.at(nxt).size() > 3)
                continue;

            return nxt;
        }
	assert(0);
    };

    place(0, 0, start);
    place(0, 1, *G.at(start).begin());

    for (int c = 2; c < N; ++c) {
        place(0, c, next_node(grid[0][c - 1], true));
    }

    for (int r = 1; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            place(r, c, next_node(grid[r - 1][c], false));
        }
    }

    assert(pos.size() == G.size());
    for (const auto& [u, nbrs] : G) {
        auto [r, c] = pos.at(u);
        for (int v : nbrs) {
            auto [vr, vc] = pos.at(v);
            assert(std::abs(r - vr) + std::abs(c - vc) == 1);
            assert(G.at(v).count(u));
        }
    }

    return pos;
}
void coordinate(
    std::unordered_map<int, std::unordered_set<int>>& G, 
    int node
) { 
    auto pos = build_grid(G);
    auto [x1, y1] = pos[1];
    auto [x2, y2] = pos[2];
    auto [x3, y3] = pos[3];
    auto [x, y] = pos[node];


    auto d1_square = (x1 - x)*(x1-x) + (y1 - y) * (y1 - y);
    auto d2_square = (x2 - x)*(x2-x) + (y2 - y) * (y2 - y);
    auto d3_square = (x3 - x)*(x3-x) + (y3 - y) * (y3 - y);
    std::cout << "d1_square: " << d1_square << std::endl;
    std::cout << "d2_square: " << d2_square << std::endl;
    std::cout << "d3_square: " << d3_square << std::endl;

    // solve x,y from the following in decimal
    // dq_squre=800=\left(x-47\right)^{2}+\left(y-30\right)^{2}
    // d2_squre=197=\left(x-29\right)^{2}+\left(y-59\right)^{2}
    // d3_square=698=\left(x-56\right)^{2}+\left(y-35\right)^{2}
}

int main() {
    // std::cout << "Hello World" << std::endl;
    std::string line;

    std::unordered_map<int, std::unordered_set<int>> G;
    while(std::getline(std::cin, line)) {
        if (line.empty()) break;
	// std::cout << "line: "<< line << std::endl;
	auto [u, v] = parse_line(std::move(line));
	for (auto& e: v) {
	    G[u].insert(e);
	    G[e].insert(u);
	}
    }

    std::cout << "part1: " << center(G) << std::endl;

    int node = 2026;
    coordinate(G, node);
    // auto [x, y] = coordinate(G, node);
    // Istd::cout << "part2: " << x << ", " << y << std::endl;


    return 0;
}
