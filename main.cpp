#include <iostream>
#include <string>
#include <sstream>
#include <vector>

std::vector<std::string> split(const std::string& line) {
	std::vector<std::string> vec;
	std::istringstream iss(line);
	std::string token;
	while (iss >> token) {
		vec.push_back(token);
	}
	return vec;
}


int main() {
	std::string line;
	for (;;) {
		std::cout << "$ " << std::flush;
		if (!std::getline(std::cin, line)) {
			break;
		}
		
		std::vector<std::string> args = split(line);
		if (args.empty()) {
			continue;
		}
		if (args[0] == "exit") {
			break;
		}

		for (const auto& arg : args) {
			std::cout << arg << std::endl;
		}
	}
}
