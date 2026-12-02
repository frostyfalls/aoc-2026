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

	std::map<char, int> waypoints = {
		{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
	};

	int previousPoint = waypoints['r'];
	int totalDistance = 0;

	for (char &p : program) {
		int distance = waypoints[p];
		if (previousPoint >= waypoints[p]) {
			distance += 6;
		}
		totalDistance += distance - previousPoint;
		previousPoint = waypoints[p];
	}
	std::println("{}", totalDistance);
}
