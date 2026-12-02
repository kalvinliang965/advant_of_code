#include <iostream>
#include <unordered_map>
#include <string>
#include <fstream>
#include <string_view>
#include <vector>
#include <utility>
#include <algorithm>

int main() {
    std::string in;
    std::unordered_map<int, int> cnt;
    while (std::getline(std::cin, in, '\n')) {
	if (in.empty()) {
	    break;
	}
	// std::cout << '\'' << in << '\'' << std::endl;
        int value = 0;
	std::string_view sv(in);
	auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), value);
	if (ec == std::errc{} && ptr == sv.data() + sv.size()) {
		cnt[value] += 1;
	} else {
		std::cerr << "Invalid integer line: " << in << '\n';
 	}
    }

    std::vector<std::pair<int, int>> v;
    for (auto [a, b]: cnt) {
	v.push_back(std::make_pair(b, a));

    }
    sort(v.rbegin(), v.rend());

    long long most = 1;
    for (int i = 0; i < v.size() && i < 3; ++i) {
	most *= v[i].second;
    }
    std::cout << "most: " << most << std::endl;

    long long least = 1;
    for (int i = v.size() - 1; i >= std::max(0, static_cast<int>(v.size() - 3)); --i) {
	least *= v[i].second;
    }
    std::cout << "least: " << least << std::endl;

    // std::cout << "Hello world" << std::endl;
    return 0;
}
