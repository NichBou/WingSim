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
	this->up = 0;
	this->down = 0;
	this->left = 0;
	this->right = 0;
}