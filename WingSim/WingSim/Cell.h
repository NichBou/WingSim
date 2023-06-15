#pragma once

#include <memory>

enum CellType {
	Obstacle = 0,
	Fluid = 1
};

class Cell
{
public:
	float v, u;
	int x, y;

	CellType type = CellType::Fluid;

	void set_position(int x, int y);

	void clear();
	void clear_values();
	void apply_force(float v, float u);
};

