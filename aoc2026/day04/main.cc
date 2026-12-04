#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

void part1() {
    // std::ifstream file("in");
    std::string line;
    size_t ans = 0;
    while (std::getline(std::cin, line)) {
	if (line.empty()) {
	    break;
	}

	bool mismatch = false;
	size_t n = 1; // length of chunk
	for (; n < line.size(); ++n) {
	    bool ok = true;
	    for (size_t i = 0; i < n; ++i) { // index in chunk
		// std::cout << "i: " << i << std::endl;
		char prev = line[i];
		for (size_t j = i + n; j < line.size(); j += n) { // index of future chunk
		    if (line[j] == '?') continue;
		    if (prev == '?') prev = line[j];
		    else if (prev != line[j]) {
			ok = false;
			break;
		    }
		}
	    }

	    if (ok) {
	        break;
	    }
	}
	// std::cout << n << std::endl;
	ans += n;

	// size_t n = 1;
    }
    std::cout << "ans: " << ans << std::endl;

}

void part2() {
    // std::ifstream file("in");
    std::string line = "";
    std::string input; 
    size_t ans = 0;
    while (std::getline(std::cin, input)) {
	if (input.empty()) {
	    break;
	}
	line += input;
    }
    size_t n = 1; // length of chunk
    for (; n < line.size(); ++n) {
	    bool ok = true;
	    for (size_t i = 0; i < n; ++i) { // index in chunk
		// std::cout << "i: " << i << std::endl;
		char prev = line[i];
		for (size_t j = i + n; j < line.size(); j += n) { // index of future chunk
		    if (line[j] == '?') continue;
		    if (prev == '?') prev = line[j];
		    else if (prev != line[j]) {
			ok = false;
			break;
		    }
		}
	    }

	    if (ok) {
		break;
	    }
    }

    std::cout << "ans: " << n << std::endl;
}

int main() {

    part2();
    return 0;
}
