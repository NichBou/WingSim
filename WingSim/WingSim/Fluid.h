#pragma once

#include <vector>

using namespace std;

class Fluid
{
private:
	int size, iter;
	float dt, diff, visc;

	std::vector<float> s;
	std::vector<float> density;
	std::vector<float> Vx;
	std::vector<float> Vy;
	std::vector<float> Vx0;
	std::vector<float> Vy0;

public:
	Fluid(int size, float dt, float diffusion, float viscosity);

	int get_size();
	float get_delta();
	float get_diffusion();
	float get_viscosity();

	float get_density(int x, int y);

	int IX(int x, int y);

	void add_density(int x, int y, float amount);
	void add_velocity(int x, int y, float amount_x, float amount_y);
	void diffuse(int b, vector<float> x, vector<float> x0);
	void lin_solve(int b, vector<float> x, vector<float> x0, float a, float c);
	void set_bnd(int b, vector<float> x);
	void project(vector<float> velocX, vector<float> velocY, vector<float> p, vector<float> div);
	void advect(int b, vector<float> d, vector<float> d0, vector<float> velocX, vector<float> velocY);

	void step();
};