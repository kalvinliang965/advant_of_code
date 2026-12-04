#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

#include <fstream>


size_t part1(std::vector<std::vector<int>>& rows) {
    size_t ans = 0;
    for (size_t r = 0; r < rows.size(); ++r) {
	auto& row = rows[r];
	size_t row_len = row.size();

	for (int i = 0; i < row_len; ++i) {
	    
	    for (int j = i + 1; j < row_len; ++j) {
	        size_t side = row[j] - row[i];
	        size_t nxt_row = r + side;
		if (nxt_row < rows.size() && !rows[nxt_row].empty()) {
		    bool found_bot_left = std::binary_search(rows[nxt_row].begin(), rows[nxt_row].end(), row[i]);
		    bool found_bot_right = std::binary_search(rows[nxt_row].begin(), rows[nxt_row].end(), row[j]);
		    if (found_bot_left && found_bot_right) {
		        ans += 1;
		    }
		}
	    }
	}
    }

    return ans;
}

size_t part2(std::vector<std::vector<int>>& rows) {
    size_t ans = part1(rows);
    for (size_t top_right_y = 0; top_right_y < rows.size(); ++top_right_y) {
	auto& cur_row = rows[top_right_y];
	for (int i = 0; i < cur_row.size(); ++i) {
	    
	    size_t top_right_x = cur_row[i];

	    for (size_t top_left_y = top_right_y + 1; top_left_y < rows.size(); ++top_left_y) {
	        auto& nxt_row = rows[top_left_y];
		auto it = std::lower_bound(nxt_row.begin(), nxt_row.end(), top_right_x);
		if (it == nxt_row.begin()) continue;
		int j = static_cast<int>(it - nxt_row.begin()) - 1;
		for (; j >= 0; --j) {
		    size_t top_left_x = nxt_row[j];

		    size_t dy = top_left_y - top_right_y;
		    size_t dx = top_right_x - top_left_x;


		    size_t bot_left_x = top_left_x + dy;
		    size_t bot_left_y = top_left_y + dx;
		    
		    size_t bot_right_x = bot_left_x + dx;
		    size_t bot_right_y = bot_left_y - dy;

		    bool check1 = 0 <= bot_left_y && bot_left_y < rows.size() && std::binary_search(rows[bot_left_y].begin(), rows[bot_left_y].end(), bot_left_x);
		    bool check2 = 0 <= bot_right_y && bot_right_y < rows.size() && std::binary_search(rows[bot_right_y].begin(), rows[bot_right_y].end(), bot_right_x);

		    if (check1 && check2) {
			ans += 1;
		    }
		}
	    }

	}
    }
    return ans;
}

int main(int argc, char** argv) {
    std::string line;

    std::vector<std::vector<int>> rows; 
    if (argc <= 1) {
	    while (std::getline(std::cin, line)) {
		if (line.empty()) {
		    break;
		}
		std::vector<int> v;
		for (int i = 0; i < line.size(); ++i) {
		    if (line[i] == '#') {
			v.push_back(i);
		    }
		}
		rows.push_back(v);
	    }
    } else {
	    std::ifstream file(argv[1]);
	    while (std::getline(file, line)) {
		if (line.empty()) {
		    break;
		}
		std::vector<int> v;
		for (int i = 0; i < line.size(); ++i) {
		    if (line[i] == '#') {
			v.push_back(i);
		    }
		}
		rows.push_back(v);
	    }
    }

    // std::cout << "part1: " << part1(rows) << std::endl;
    std::cout << "part2: " << part2(rows) << std::endl;

    return 0;
}
