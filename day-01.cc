// SPDX-License-Identifier: GPL-3.0-only

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <print>
#include <string>
#include <vector>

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
	std::string line;

	std::vector<int> ids;
	while (std::getline(inputFile, line)) {
		ids.push_back(std::stoi(line));
	}

	std::map<int, size_t> idCounts;
	for (const auto &id : ids) {
		++idCounts[id];
	}

	std::vector<std::pair<int, size_t>> idPairs;
	for (const auto &[id, count] : idCounts) {
		idPairs.emplace_back(id, count);
	}

	std::sort(std::begin(idPairs), std::end(idPairs),
			[](auto &a, auto &b) { return a.second > b.second; });

	size_t i = 1;
	int topMultiplied = 1;
	for (const auto &[id, count] : idPairs) {
		if (i > 3)
			break;
		topMultiplied *= id;
		++i;
	}
	std::println("{}", topMultiplied);

	std::sort(std::begin(idPairs), std::end(idPairs),
			[](auto &a, auto &b) { return a.second < b.second; });

	i = 1;
	int bottomMultiplied = 1;
	for (const auto &[id, count] : idPairs) {
		if (i > 3)
			break;
		bottomMultiplied *= id;
		++i;
	}
	std::println("{}", bottomMultiplied);
}
