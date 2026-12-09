#pragma once

// The layout of the city. Everything that needs to know where the roads and the
// buildings are (City, Roads, and later the collision) reads it from here.

const int   GRID_SIZE  = 43;      // cells per side
const int   ROAD_EVERY = 6;       // every 6th cell row/column is a road (5 cells of buildings between two roads)
const float CELL_SIZE  = 6.0f;    // size of one cell in the world

// Is this row/column of cells a road?
inline bool isRoadIndex(int i) { return i % ROAD_EVERY == 0; }

// World coordinate of the low edge (smallest x or z) of a cell. The city is centered on 0,0.
inline float cellToWorld(int cell) { return (cell - GRID_SIZE / 2.0f) * CELL_SIZE; }