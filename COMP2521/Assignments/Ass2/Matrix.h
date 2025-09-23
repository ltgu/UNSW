#ifndef MATRIX_H
#define MATRIX_H

#include "Wall.h"

void freeBoolMatrix (Wall w, bool **m);
void freeRockMatrix (Wall w, struct rock **m);
struct rock **createRockMatrix (Wall w);
bool **createBoolMatrix (Wall w);

#endif