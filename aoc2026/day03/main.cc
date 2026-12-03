#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string line;

    int level = 0;
    std::vector<std::vector<char>> M;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
	    break;
        }
	std::vector<char> v;
	for (auto c: line) {
	    v.push_back(c);
	}
        M.push_back(v);

    }

    // print the input
    for (auto& r: M) {
        for (auto e: r) {
            std::cout << e << ", ";
        }
        std::cout << std::endl;
    }

    int m = M.size();
    if (m <= 1) {
        std::cout << "0" << std::endl;
	return 0;
    }
    int n = M[0].size();

    // TODO: we dont really need M
    std::vector<std::vector<int>> rows(m); // rows[i]: list of colid at row i
    std::vector<std::vector<int>> cols(n); // cols[i]: list of rowid at col i
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (M[i][j] == '#') {
                 cols[j].push_back(i);
                 rows[i].push_back(j);
            }
        }
    }

    for (auto r: rows) {

    }

    return 0;
}
