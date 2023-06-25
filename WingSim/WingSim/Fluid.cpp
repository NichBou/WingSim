#include "Fluid.h"

#include <array>

Fluid::Fluid(int size, float dt, float diffusion, float viscosity)
{
	this->iter = 16;

	this->size = size;
	this->dt = dt;
	this->diff = diffusion;
	this->visc = viscosity;

	int length = size * size;

	s = std::vector<float>(length, 0);
	density = std::vector<float>(length, 0);

	Vx = std::vector<float>(length, 0);
	Vy = std::vector<float>(length, 0);

	Vx0 = std::vector<float>(length, 0);
	Vy0 = std::vector<float>(length, 0);
}

int Fluid::get_size()
{
	return this->size;
}

float Fluid::get_delta()
{
	return this->dt;
}

float Fluid::get_diffusion()
{
	return this->diff;
}

float Fluid::get_viscosity()
{
	return this->visc;
}

float Fluid::get_density(int x, int y)
{
	return density[IX(x, y)];
}

int Fluid::IX(int x, int y)
{
	return x + y * size;
}

void Fluid::add_density(int x, int y, float amount)
{
	this->density[IX(x, y)] += amount;
}

void Fluid::add_velocity(int x, int y, float amount_x, float amount_y)
{
	int index = IX(x, y);
	this->Vx[index] += amount_x;
	this->Vy[index] += amount_y;
}

void Fluid::diffuse(int b, std::vector<float> x, std::vector<float> x0)
{
	float a = dt * diff * (size - 2) * (size - 2);
	lin_solve(b, x, x0, a, 1 + 6 * a);
}

void Fluid::lin_solve(int b, std::vector<float> x, std::vector<float> x0, float a, float c)
{
	float cRecip = 1.0 / c;
	for (int k = 0; k < iter; k++) {
		for (int j = 1; j < size - 1; j++) {
			for (int i = 1; i < size - 1; i++) {
				x[IX(i, j)] =
					(x0[IX(i, j)] +
						a *
						(x[IX(i + 1, j)] +
							x[IX(i - 1, j)] +
							x[IX(i, j + 1)] +
							x[IX(i, j - 1)])) *
					cRecip;
			}
		}
		set_bnd(b, x);
	}
}

void Fluid::set_bnd(int b, std::vector<float> x)
{
	for (int i = 1; i < size - 1; i++) {
		x[IX(i, 0)] = b == 2 ? -x[IX(i, 1)] : x[IX(i, 1)];
		x[IX(i, size - 1)] = b == 2 ? -x[IX(i, size - 2)] : x[IX(i, size - 2)];
	}
	for (int j = 1; j < size - 1; j++) {
		x[IX(0, j)] = b == 1 ? -x[IX(1, j)] : x[IX(1, j)];
		x[IX(size - 1, j)] = b == 1 ? -x[IX(size - 2, j)] : x[IX(size - 2, j)];
	}

	x[IX(0, 0)] = 0.5 * (x[IX(1, 0)] + x[IX(0, 1)]);
	x[IX(0, size - 1)] = 0.5 * (x[IX(1, size - 1)] + x[IX(0, size - 2)]);
	x[IX(size - 1, 0)] = 0.5 * (x[IX(size - 2, 0)] + x[IX(size - 1, 1)]);
	x[IX(size - 1, size - 1)] = 0.5 * (x[IX(size - 2, size - 1)] + x[IX(size - 1, size - 2)]);
}

void Fluid::project(std::vector<float> velocX, std::vector<float> velocY, std::vector<float> p, std::vector<float> div)
{
	for (int j = 1; j < size - 1; j++) {
		for (int i = 1; i < size - 1; i++) {
			div[IX(i, j)] =
				(-0.5 *
					(velocX[IX(i + 1, j)] -
						velocX[IX(i - 1, j)] +
						velocY[IX(i, j + 1)] -
						velocY[IX(i, j - 1)])) /
				size;
			p[IX(i, j)] = 0;
		}
	}

	set_bnd(0, div);
	set_bnd(0, p);
	lin_solve(0, p, div, 1, 6);

	for (int j = 1; j < size - 1; j++) {
		for (int i = 1; i < size - 1; i++) {
			velocX[IX(i, j)] -= 0.5 * (p[IX(i + 1, j)] - p[IX(i - 1, j)]) * size;
			velocY[IX(i, j)] -= 0.5 * (p[IX(i, j + 1)] - p[IX(i, j - 1)]) * size;
		}
	}

	set_bnd(1, velocX);
	set_bnd(2, velocY);
}

void Fluid::advect(int b, std::vector<float> d, std::vector<float> d0, std::vector<float> velocX, std::vector<float> velocY)
{
	float i0, i1, j0, j1;

	float dtx = dt * (size - 2);
	float dty = dt * (size - 2);

	float s0, s1, t0, t1;
	float tmp1, tmp2, tmp3, x, y;

	float Nfloat = size - 2;
	float ifloat, jfloat;
	int i, j, k;

	for (j = 1, jfloat = 1; j < size - 1; j++, jfloat++) {
		for (i = 1, ifloat = 1; i < size - 1; i++, ifloat++) {
			tmp1 = dtx * velocX[IX(i, j)];
			tmp2 = dty * velocY[IX(i, j)];
			x = ifloat - tmp1;
			y = jfloat - tmp2;

			if (x < 0.5) x = 0.5;
			if (x > Nfloat + 0.5) x = Nfloat + 0.5;
			i0 = floor(x);
			i1 = i0 + 1.0;
			if (y < 0.5) y = 0.5;
			if (y > Nfloat + 0.5) y = Nfloat + 0.5;
			j0 = floor(y);
			j1 = j0 + 1.0;

			s1 = x - i0;
			s0 = 1.0 - s1;
			t1 = y - j0;
			t0 = 1.0 - t1;

			int i0i = (int)i0;
			int i1i = (int)i1;
			int j0i = (int)j0;
			int j1i = (int)j1;

			d[IX(i, j)] =
				s0 * (t0 * d0[IX(i0i, j0i)] + t1 * d0[IX(i0i, j1i)]) +
				s1 * (t0 * d0[IX(i1i, j0i)] + t1 * d0[IX(i1i, j1i)]);
		}
	}

	set_bnd(b, d);
}

void Fluid::step()
{
	diffuse(1, Vx0, Vx);
	diffuse(2, Vy0, Vy);

	project(Vx0, Vy0, Vx, Vy);

	advect(1, Vx, Vx0, Vx0, Vy0);
	advect(2, Vy, Vy0, Vx0, Vy0);

	project(Vx, Vy, Vx0, Vy0);

	diffuse(0, s, density);
	advect(0, density, s, Vx, Vy);
}
