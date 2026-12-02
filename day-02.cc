// SPDX-License-Identifier: GPL-3.0-only

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <print>
#include <string>

int main(int argc, char **argv)
{
	std::string argv0 = argv[0];
	--argc, ++argv;

	if (argc > 1) {
		std::println(stderr, "usage: {} [path]", argv0);
		std::exit(EXIT_FAILURE);
	}

	std::filesystem::path inputPath = argc > 0 ? argv[0] : AOC_INPUT;
	--argc, ++argv;

	std::ifstream inputFile(inputPath);
	if (!inputFile) {
		std::println(stderr, "{}: {}: {}", argv0, inputPath.string(),
				std::strerror(errno));
		std::exit(EXIT_FAILURE);
	}

	std::string program;
	std::getline(inputFile, program);

	std::map<char, int> positions;
	positions['r'] = 0;
	positions['o'] = 1;
	positions['y'] = 2;
	positions['g'] = 3;
	positions['b'] = 4;
	positions['v'] = 5;
	int prevPos = positions['r'];
	int distance = 0;

	for (char &c : program) {
		int pos = positions[c];
		if (prevPos >= pos) {
			distance += 6;
		}
		distance += pos - prevPos;
		prevPos = pos;
	}
	std::println("{}", distance);
}
