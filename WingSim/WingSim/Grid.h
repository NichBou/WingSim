#pragma once

#include <vector>
#include <stdexcept>
#include <array>

#include "Cell.h"

class Grid
{
private:
	std::vector<Cell> another_test;
	std::vector<Cell> grid;
	int width, height, length;

public:
	Grid(int width, int height, int prefill_value = 0.0f);
	~Grid();

	void clear();
	void clear_values();
	std::array<int, 2> get_size();

	Cell& get(int x, int y);
	std::vector<Cell>::iterator get_iterator_begin();
	std::vector<Cell>::iterator get_iterator_end();

	static int calculate_edge_count(int width, int height);
};