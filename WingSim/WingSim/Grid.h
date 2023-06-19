#pragma once

#include <vector>
#include <stdexcept>
#include <array>

enum CellType {
	Obstacle = 0,
	Fluid = 1
};

struct Cell
{
	int x, y;
	float u, v = 0;

	CellType type = CellType::Fluid;

	float p = 0.0f;
};

class Grid
{
private:
	std::vector<Cell> grid;
	int width, height, length;

public:
	Grid(int width, int height);
	~Grid();

	void clear();
	void clear_values();
	std::array<int, 2> get_size();

	Cell& get(int x, int y);
	std::vector<Cell>::iterator get_iterator_begin();
	std::vector<Cell>::iterator get_iterator_end();
};