#include <iostream>
#include <string>
#include <string_view>
#include <sstream>
#include <vector>
#include <cassert>
#include <variant>
#include <unordered_set>
#include <cmath>
#include <algorithm>
#include <queue>

struct Value { size_t value; };
struct Mul { size_t value; };
struct Div { size_t value; };
struct Swap { size_t from; size_t to; };
struct Oct {};
struct Bksp {};

using Token = std::variant<Value, Mul, Div, Swap, Oct, Bksp>;

template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

void processToken(const Token& token, size_t& ans) {
    std::visit(overloaded {
        [&](const Value& v) { 
	    size_t t = ans * 10 + v.value;
	    std::string t_str = std::to_string(t);
	    if (t_str.size() <= 4) {
	        ans = t;
	    }
            std::cout << "Value: " << v.value << "\n"; 
        },
        [&](const Mul& m) { 
	    size_t t = ans * m.value;
	    std::string t_str = std::to_string(t);
	    if (t_str.size() <= 4) {
	        ans = t;
	    }
            std::cout << "Mul: " << m.value << "\n"; 
        },
        [&](const Div& d) { 
	    ans /= d.value;
            std::cout << "Div: " << d.value << "\n"; 
        },
        [&](const Swap& s) { 
	    std::string ans_str = std::to_string(ans);
	    assert(ans_str.size() <= 4);
	    ans = 0;
	    for (auto&c: ans_str) {
	        size_t d = c - '0';
		assert(0 <= d && d <= 9);
		if (d == s.from) {
		    ans = ans * 10 + s.to;
	        } else {
		    ans = ans * 10 + d;
		}
	    }

            std::cout << "Swap from " << s.from << " to " << s.to << "\n"; 
        },
        [&](const Oct&) { 
	    size_t oct = 0;
	    size_t t = ans;
	    size_t m = 1;
	    while (t > 0) {
	        oct += (t % 8) * m;
		t /= 8;
		m *= 10;
	    }
	    std::string oct_str = std::to_string(oct);
	    if (oct_str.size() <= 4) {
	        ans = oct;
	    }
            std::cout << "Oct\n"; 
	
        },
        [&](const Bksp&) { 
	    std::string ans_str = std::to_string(ans);
	    assert(ans_str.size() <= 4);
	    ans = 0;
	    for (int i = 0; i < ans_str.size() - 1; ++i) {
	        size_t d = ans_str[i] - '0';
		assert(0 <= d && d <= 9);
		ans = ans * 10 + d;
	    }
            std::cout << "Bksp\n"; 
        }
    }, token);
}
int main() {

    std::string line;
    
    while(std::getline(std::cin, line)) {
        if (line.empty()) {
	    break;
	}
	std::cout << line << std::endl;
	std::vector<char> buffer(line.begin(), line.end());
	size_t cur{};

	std::vector<Token> tokens;
	while (cur < buffer.size()) {
		std::string s;
		// trim until [
		while (cur < buffer.size() && buffer[cur] != '[') {
		    cur++;
		}
		assert(cur < buffer.size() && buffer[cur++] == '[');
		// trim until ]
		while (cur < buffer.size() && buffer[cur] != ']') {
		    s += buffer[cur++];
		}
		assert(cur < buffer.size() && buffer[cur++] == ']');

		std::cout << "s :" << s << std::endl;

		// tokenize
		if (s == "oct") {
		    tokens.push_back(Oct{});
		} 

		else if (s == "bksp") {
		    tokens.push_back(Bksp{});
		} 

		else if (s.find("->") != std::string::npos){
		    size_t from{};
		    size_t to{};
		    size_t split = s.find("->");
		    for (int i = 0; i < split; ++i) {
			int d = s[i] - '0';
			assert(0 <= d && d <= 9);
			from = from * 10 + d;
		    }
		    for (int i = split + 2; i < s.size(); ++i) {
			int d = s[i] - '0';
			assert(0 <= d && d <= 9);
			to = to * 10 + d;
		    }
		    tokens.push_back(Swap{from, to});
		}

		else if (s.size() > 0 &&  s[0] == '*') {
		    size_t value{};
		    for (size_t i = 1; i < s.size(); ++i) {
			int d = s[i] - '0';
			assert(0 <= d && d <= 9);
			value = value * 10 + d;
		    }
		    tokens.push_back(Mul{value});
		}

		else if (s.size() > 0 &&  s[0] == '/') {
		    size_t value{};
		    for (size_t i = 1; i < s.size(); ++i) {
			int d = s[i] - '0';
			assert(0 <= d && d <= 9);
			value = value * 10 + d;
		    }
		    tokens.push_back(Div{value});
		} 

		else {
		    size_t value{};
		    for (size_t i = 0; i < s.size(); ++i) {
			int d = s[i] - '0';
			assert(0 <= d && d <= 9);
			value = value * 10 + d;
		    }
		    tokens.push_back(Value{value});
		}
	}
	
        std::unordered_set<size_t> reachable_values;
        std::queue<size_t> q;
        reachable_values.insert(0);
        q.push(0);
	while (!q.empty()) {
	    size_t current = q.front();
	    q.pop();
	    for (const auto& token : tokens) {
		    size_t next_val = current;
		    processToken(token, next_val); 

		    if (reachable_values.insert(next_val).second) {
			q.push(next_val);
		    }
		}
	    }
	    size_t ans = 0;
	    for (size_t val : reachable_values) {
		ans += val;
	    }
	    std::cout << "ans: " << ans << std::endl;
        }

    return 0;
}
