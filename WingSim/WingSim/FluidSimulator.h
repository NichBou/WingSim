#pragma once

#include <memory>
#include "Grid.h"
#include <imgui.h>

class FluidSimulator
{
private:
	std::unique_ptr<Grid> current_step;
	std::unique_ptr<Grid> next_step;
	float inverse_dt = 60;
	float gravity = -9.81f;
	int projection_iterations = 40;
	float overrelaxation = 1.9f;
	float density = 1000.0f;

	// what is that?
	float grid_spacing = 50.0f;

	bool use_overrelaxation = true;

	bool show_pressure = false;
	bool show_streamlines = false;
	bool show_smoke = false;
	bool show_velocities = false;

	float get_dt();

	void update_velocity();
	void project();
	void advect();

public:
	FluidSimulator(int width, int height);

	std::array<int, 2> get_grid_size();
	void set_obstacle_cell(int x, int y);
	void set_fluid_cell(int x, int y);
	Cell get_cell(int x, int y);
	bool is_cell_obstacle(int x, int y);
	void clear();
	std::vector<Cell>::iterator get_iterator_begin();
	std::vector<Cell>::iterator get_iterator_end();

	void step();
};

