#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <climits>

int main() {

	std::string waypoints = "roygbv";
	std::string dwaypoints = "roygbvroygbv"; // double way points
	std::vector<std::vector<int>> G(26, std::vector<int>(26, INT_MAX));
	for (int l = 0; l  < dwaypoints.size(); ++l) {
		int l_idx = dwaypoints[l] - 'a';
		assert(0 <= l_idx && l_idx <= 26);
		// G[l_idx][l_idx] = 6;
		for (int r = l + 1; r < dwaypoints.size(); ++r) {
			int r_idx = dwaypoints[r] - 'a';
			assert(0 <= r_idx && r_idx <= 26);
			G[l_idx][r_idx] = std::min(G[l_idx][r_idx], r - l);
		}
	}

	// std::cout << "r->o: " << G['r' - 'a']['o' - 'a'] << std::endl;
	// std::cout << "r->y: " << G['r' - 'a']['y' - 'a'] << std::endl;
	// std::cout << "r->v: " << G['r' - 'a']['v' - 'a'] << std::endl;
	
	std::string line;
	while (std::getline(std::cin, line)) {
		if (line.empty()) {
			break;
		}

		int part1 = 0;
		int prev = 'r' - 'a'; // always start at r
		for (char c: line) {
		    int idx = c - 'a';
		    assert(0 <= idx && idx <= 26);
		    part1 += G[prev][idx];
		    prev = idx; 
		}
		std::cout << "part1: "<< part1 << std::endl;

		std::vector<int> cnt(26);
		int part2 = 0;
		for (char c: line) {
		    int idx = c - 'a';
		    assert(0 <= idx && idx <= 26);
		    cnt[idx] += 1;
		}
		prev = 'r' - 'a';
		for (auto c: std::string("rvbgyo")) {
		    int idx = c - 'a';
		    assert(0 <= idx && idx <= 26);
		    if (cnt[idx] > 0) {
		        part2 += ((cnt[idx] - 1) * waypoints.size()) + G[prev][idx];
			prev = idx;
		    }
		}
		std::cout << "part2: "<< part2 << std::endl;
	}


	
}
