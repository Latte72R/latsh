#include <iostream>
#include <string>

int main() {
	std::string line;
	for (;;) {
		std::cout << "$ " << std::flush;
		if (!std::getline(std::cin, line)) {
			break;
		}
		if (line == "exit") {
			break;
		}
		std::cout << line << std::endl;
	}
}
