#include "FluidSimulator.h"

FluidSimulator::FluidSimulator(int width, int height)
{
	simulation_grid = std::make_unique<Grid>(width, height);
}

std::array<int, 2> FluidSimulator::get_simulation_size()
{
	return this->simulation_grid->get_size();
}

void FluidSimulator::set_obstacle_cell(int x, int y)
{
	Cell& cell = this->simulation_grid->get(x, y);
	cell.type = Obstacle;
}

void FluidSimulator::set_fluid_cell(int x, int y)
{
	Cell& cell = this->simulation_grid->get(x, y);
	cell.type = Fluid;
}

Cell FluidSimulator::get_cell(int x, int y)
{
	return this->simulation_grid->get(x, y);
}

std::vector<Cell>::iterator FluidSimulator::get_iterator_begin()
{
	return this->simulation_grid->get_iterator_begin();
}

std::vector<Cell>::iterator FluidSimulator::get_iterator_end()
{
	return this->simulation_grid->get_iterator_end();
}