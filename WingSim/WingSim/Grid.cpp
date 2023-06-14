#include "Grid.h"

Grid::Grid(int width, int height, int prefill_value)
{
	this->width = width;
	this->height = height;

	this->length = width * height;

	this->grid.resize(length);

	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			this->grid.push_back(Cell());
			this->get(x, y).set_position(x, y);
		}
	}
}
Grid::~Grid() { }

void Grid::clear()
{
	for (int i = 0; i < this->grid.size(); i++)
	{
		grid[i].clear();
	}
}

void Grid::clear_values()
{
	for (int i = 0; i < this->grid.size(); i++)
	{
		grid[i].clear_values();
	}
}

std::array<int, 2> Grid::get_size()
{
	return std::array<int, 2> { this->width, this->height };
}

Cell& Grid::get(int x, int y)
{
	int index = x + y * this->width;

	if (index < 0 || index >= length)
		throw std::out_of_range("Out of range access to grid!");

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

int Grid::calculate_edge_count(int width, int height)
{
	return 2 * width * height + width + height;
}
