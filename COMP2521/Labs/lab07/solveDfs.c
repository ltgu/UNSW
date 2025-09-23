// DFS maze solver

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Cell.h"
#include "matrix.h"
#include "Maze.h"
#include "Stack.h"

void newEdge (Stack s, Cell w, Cell v, Cell **pre);

bool solve(Maze m) {
    int rows = MazeHeight(m);
    int cols = MazeWidth(m);
    Cell start = MazeGetStart(m);

    bool **visited = createBoolMatrix(rows, cols);
    Cell **pre = createCellMatrix(rows, cols);

    Stack s = StackNew();
    StackPush(s, start);

    while (!StackIsEmpty(s)) {
        Cell v = StackPop(s);
        
        if (visited[v.row][v.col] == true) continue;
        visited[v.row][v.col] = true;

        if (MazeVisit(m, v)){
            while ((v.row != 0 && v.col != 0)) {
                MazeMarkPath(m, v);
                v = pre[v.row][v.col];
            }
            MazeMarkPath(m, v);
            freeBoolMatrix(visited);
            freeCellMatrix(pre);
            StackFree(s);
            return true;
        } else {
            Cell w;
            if (!(v.row == rows)) {
                if (visited[v.row + 1][v.col] == false){
                    w.row = v.row + 1;
                    w.col = v.col;
                    if (!MazeIsWall(m, w)) newEdge(s, w, v, pre);
                }
            }
            if (!(v.col == cols)) {
                if (visited[v.row][v.col + 1] == false) {
                    w.row = v.row;
                    w.col = v.col + 1;
                    if (!MazeIsWall(m, w)) newEdge(s, w, v, pre);
                }
            }
            if (!(v.col == 0)) {
                if (visited[v.row][v.col - 1] == false) {
                    w.row = v.row;
                    w.col = v.col - 1;
                    if (!MazeIsWall(m, w)) newEdge(s, w, v, pre);
                }
            }
            if (!(v.row == 0)) {
                if (visited[v.row - 1][v.col] == false) {
                    w.row = v.row - 1;
                    w.col = v.col;
                    if (!MazeIsWall(m, w)) newEdge(s, w, v, pre);
                }
            }

        }

    }
    freeBoolMatrix(visited);
    freeCellMatrix(pre);
    StackFree(s);
    return false;
}

void newEdge (Stack s, Cell w, Cell v, Cell **pre) {
    StackPush(s, w);
    pre[w.row][w.col] = v;
}