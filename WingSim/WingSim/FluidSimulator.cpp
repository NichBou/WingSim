#include "FluidSimulator.h"

float FluidSimulator::get_dt()
{
	return 1 / this->inverse_dt;
}

FluidSimulator::FluidSimulator(int width, int height)
{
	current_step = std::make_unique<Grid>(width, height);
	next_step = std::make_unique<Grid>(width, height);
}

std::array<int, 2> FluidSimulator::get_grid_size()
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
	auto grid_size = this->get_grid_size();

	// Is out of bounds (and therefore an obstacle)
	if (x < 0 || x >= grid_size[0] || y < 0 || y >= grid_size[1])
		return Cell { -1, -1, 0, 0, Obstacle};

	return this->current_step->get(x, y);
}

bool FluidSimulator::is_cell_obstacle(int x, int y)
{
	auto grid_size = this->get_grid_size();

	// Is out of bounds (and therefore an obstacle)
	if (x < 0 || x >= grid_size[0])
		return true;

	if (y < 0 || y >= grid_size[1])
		return true;

	// Is marked as an obstacle
	return this->get_cell(x, y).type == Obstacle;
}

void FluidSimulator::clear()
{
	this->current_step->clear();
	this->next_step->clear();
}

std::vector<Cell>::iterator FluidSimulator::get_iterator_begin()
{
	return this->current_step->get_iterator_begin();
}

std::vector<Cell>::iterator FluidSimulator::get_iterator_end()
{
	return this->current_step->get_iterator_end();
}

// modify velocity values based on external forces
void FluidSimulator::update_velocity()
{
	for (auto cell = get_iterator_begin(); cell != get_iterator_end(); ++cell)
	{
		if (cell->type == Fluid)
			cell->v += this->get_dt() * gravity;
	}
}

// make the fluid incompressible
void FluidSimulator::project()
{
	auto grid_size = this->get_grid_size();
	
	for (int i = 0; i < this->projection_iterations; i++)
	{
		for (int y = 0; y < grid_size[1]; y++)
		{
			for (int x = 0; x < grid_size[0]; x++)
			{
				Cell current = get_cell(x, y);
				Cell right = get_cell(x + 1, y);
				Cell up = get_cell(x, y + 1);

				// Calculate divergence
				float d = current.u + current.v - right.u - get_cell(x, y + 1).v;

				// Implement overrelaxation
				if (use_overrelaxation)
					d *= overrelaxation;

				// Count of bordering fluid cells
				int s = get_cell(x - 1, y).type + right.type + get_cell(x, y - 1).type + up.type;

				// Adjust divergence to be incompressible
				float d_adjust = d / s;

				current.u -= d_adjust * current.type;
				current.v -= d_adjust * current.type;
				right.u += d_adjust * right.type;
				up.v += d_adjust * up.type;

				current.p += d_adjust * ((density * grid_spacing) / get_dt());
			}
		}
	}
}

// Move the velocity field by using Semi-Lagrangian Advection.
void FluidSimulator::advect()
{

}

// go a step through the simulation
void FluidSimulator::step()
{
	update_velocity();
	project();
	advect();
}