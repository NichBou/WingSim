#pragma once

#include <memory>

enum CellType {
	Obstacle = 0,
	Fluid = 1
};

class Cell
{
public:
	std::shared_ptr<float> up;
	std::shared_ptr<float> down;
	std::shared_ptr<float> left;
	std::shared_ptr<float> right;

	int x, y;

	CellType type = CellType::Fluid;

	void set_position(int x, int y);

	void clear();
	void clear_values();
};

