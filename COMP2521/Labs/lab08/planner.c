// Algorithms to design electrical grids

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"
#include "Place.h"
#include "PQ.h"

void newGrid(Graph g, Place cities[], int numCities, Place powerPlant);
void newPowerLines(Graph g, Place cities[], int numCities, Place powerPlant, PowerLine powerLines[]);

////////////////////////////////////////////////////////////////////////
// Your task

/**
 * Designs  a minimal cost electrical grid that will deliver electricity
 * from a power plant to all the given cities. Power lines must be built
 * between cities or between a city and a power plant.  Cost is directly
 * proportional to the total length of power lines used.
 * Assumes  that  numCities  is at least 1 (numCities is the size of the
 * cities array).
 * Stores the power lines that need to be built in the given  powerLines
 * array, and returns the number of power lines stored. Assumes that the
 * powerLines array is large enough to store all required power lines.
 */
int planGrid1(Place cities[], int numCities, Place powerPlant,
              PowerLine powerLines[]) {
    Graph grid = GraphNew(numCities + 1);
    newGrid(grid, cities, numCities, powerPlant);

    Graph mst = GraphMST(grid);
    newPowerLines(mst, cities, numCities, powerPlant, powerLines);

    GraphFree(grid);
    GraphFree(mst);

    return numCities;
}

void newGrid(Graph g, Place cities[], int numCities, Place powerPlant) {
    for (int i = 0; i < numCities; i++) {
        int x1 = cities[i].x;
        int y1 = cities[i].y;
        int ppx = powerPlant.x - x1;
        int ppy = powerPlant.y - y1;
        Edge pp = {
            .v = numCities, 
            .w = i, 
            .weight = sqrt(pow(ppx, 2) + pow(ppy, 2))
        };
        GraphInsertEdge(g, pp);
        for (int j = 0; j < numCities; j++) {
            if (i == j) continue;
            int x2 = cities[j].x;
            int y2 = cities[j].y;
            Edge new = {
                .v = i, 
                .w = j, 
                .weight = sqrt(pow((x1-x2),2) + pow((y1-y2),2))
            };
            GraphInsertEdge(g, new);
        }
    }
}

void newPowerLines(Graph g, Place cities[], int numCities, 
    Place powerPlant, PowerLine powerLines[]) {
    int k = 0;
    for (int i = 0; i < numCities + 1; i++) {
        for (int j = i; j < numCities + 1; j++) {
            if (GraphRemoveEdge(g, i, j)) {
                PowerLine new = {
                    .p1 = (i < numCities) ? cities[i] : powerPlant,
                    .p2 = (j < numCities) ? cities[j] : powerPlant
                };
                powerLines[k] = new;
                k++;
            }
        }
    }
}
////////////////////////////////////////////////////////////////////////
// Optional task

/**
 * Designs  a minimal cost electrical grid that will deliver electricity
 * to all the given cities.  Power lines must be built between cities or
 * between a city and a power plant.  Cost is directly  proportional  to
 * the  total  length of power lines used.  Assume that each power plant
 * generates enough electricity to supply all cities, so not  all  power
 * plants need to be used.
 * Assumes  that  numCities and numPowerPlants are at least 1 (numCities
 * and numPowerPlants are the sizes of the cities and powerPlants arrays
 * respectively).
 * Stores the power lines that need to be built in the given  powerLines
 * array, and returns the number of power lines stored. Assumes that the
 * powerLines array is large enough to store all required power lines.
 */
int planGrid2(Place cities[], int numCities,
              Place powerPlants[], int numPowerPlants,
              PowerLine powerLines[]) {
    // TODO: Complete this function
    return 0;
}
