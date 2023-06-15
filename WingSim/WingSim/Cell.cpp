#include "Cell.h"

void Cell::set_position(int x, int y)
{
	this->x = x;
	this->y = y;
}

void Cell::clear()
{
	this->clear_values();
	this->type = CellType::Fluid;
}

void Cell::clear_values()
{
	this->v = 0;
	this->u = 0;
}

void Cell::apply_force(float v, float u)
{
	this->v += v;
	this->u += u;
}
