#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main() {
    std::string line;

    std::vector<std::vector<int>> rows; 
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
			// std::cout << "Found: " << i << ", " << j << std::endl;
		        ans += 1;
		    }
		}
	    }
	}
    }

    std::cout << "ans: " << ans << std::endl;

    return 0;
}
