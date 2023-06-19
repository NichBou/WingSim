#include "Grid.h"

Grid::Grid(int width, int height)
{
	this->width = width;
	this->height = height;

	this->length = width * height;

	this->grid.resize(length);

	for (int _y = 0; _y < height; _y++)
	{
		for (int _x = 0; _x < width; _x++)
		{
			this->grid.push_back(Cell { _x, _y });
		}
	}
}
Grid::~Grid() { }

void Grid::clear()
{
	for (int i = 0; i < this->grid.size(); i++)
	{
		grid[i].u = 0.0f;
		grid[i].v = 0.0f;
		grid[i].type = Fluid;
		grid[i].p = 0.0f;
	}
}

void Grid::clear_values()
{
	for (int i = 0; i < this->grid.size(); i++)
	{
		grid[i].u = 0.0f;
		grid[i].v = 0.0f;
		grid[i].p = 0.0f;
	}
}

std::array<int, 2> Grid::get_size()
{
	return std::array<int, 2> { this->width, this->height };
}

Cell& Grid::get(int x, int y)
{
	int index = x + y * this->width;

	return this->grid[index];
}

std::vector<Cell>::iterator Grid::get_iterator_begin()
{
	return this->grid.begin();
}

std::vector<Cell>::iterator Grid::get_iterator_end()
{
	return this->grid.end();
}
