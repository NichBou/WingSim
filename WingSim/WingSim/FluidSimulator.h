#pragma once

#include <memory>
#include "Grid.h"
#include <imgui.h>
#include "Cell.h"

class FluidSimulator
{
private:
	std::unique_ptr<Grid> simulation_grid;

public:
	FluidSimulator(int width, int height);

	std::array<int, 2> get_simulation_size();
	void set_obstacle_cell(int x, int y);
	void set_fluid_cell(int x, int y);
	Cell get_cell(int x, int y);
	std::vector<Cell>::iterator get_iterator_begin();
	std::vector<Cell>::iterator get_iterator_end();

};

