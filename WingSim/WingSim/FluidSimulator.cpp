#include "FluidSimulator.h"

float FluidSimulator::get_dt()
{
	return 1 / this->inverse_dt;
}

FluidSimulator::FluidSimulator(int width, int height)
{
	current_step = std::make_unique<Grid>(width, height);
}

std::array<int, 2> FluidSimulator::get_simulation_size()
{
	return this->current_step->get_size();
}

void FluidSimulator::set_obstacle_cell(int x, int y)
{
	Cell& cell = this->current_step->get(x, y);
	cell.type = Obstacle;
}

void FluidSimulator::set_fluid_cell(int x, int y)
{
	Cell& cell = this->current_step->get(x, y);
	cell.type = Fluid;
}

Cell FluidSimulator::get_cell(int x, int y)
{
	return this->current_step->get(x, y);
}

std::vector<Cell>::iterator FluidSimulator::get_iterator_begin()
{
	return this->current_step->get_iterator_begin();
}

std::vector<Cell>::iterator FluidSimulator::get_iterator_end()
{
	return this->current_step->get_iterator_end();
}

void FluidSimulator::update_velocity()
{
	for (auto cell = get_iterator_begin(); cell != get_iterator_end(); ++cell)
	{
		// TODO: modify values
		// v += dt * g | Gravity
		cell->apply_force(this->get_dt() * -9.81f, 0.0f);
	}
}

void FluidSimulator::projection()
{
	// 

}

void FluidSimulator::advection()
{

}
