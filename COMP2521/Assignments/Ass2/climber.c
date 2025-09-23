// COMP2521 Assignment 2 - Bouldering
//
// Implementation of boulder climbing algorithms
//
// Author:
// Louie Gu (z5419487@ad.unsw.edu.au)
//
// Written: 18/04/2023

#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "climber.h"
#include "Wall.h"
#include "Queue.h"
#include "Graph.h"

static double getDistance(int r1, int c1, int r2, int c2);
static bool isInRange(struct rock r1, struct rock r2, int reach);
static Graph getGraph(Wall w, int reach, int n, struct rock rocks[], int energyCosts[]);
static int bfs(Graph g, Wall w, int vertices, int path[]);
static struct path convertPath(int path[], struct rock rocks[], int index);
static int dijkstra(Graph g, int start, int end, int path[]);

// from distance formula given. gets distance between (r1, c1) and (r2, c2)
static double getDistance(int r1, int c1, int r2, int c2) {
    return sqrt((r1 - r2)*(r1 - r2) + (c1 - c2)*(c1 - c2));
}

// checks if 2 rocks are within reach
static bool isInRange(struct rock r1, struct rock r2, int reach) {
    return (getDistance(r1.row, r1.col, r2.row, r2.col) <= reach);
}

// given a wall, amount of rocks, and energy cost array,
// places the given rocks of the wall into a graph with edges
// weighted according to energyCost[rock colour].
// rocks within range of each other are connected as directed edges,
// with the weight being the cost of the end vertex.
// any rocks within range of roof and/or floor are also connected as
// edge.
static Graph getGraph(Wall w, int reach, int n, struct rock rocks[], int energyCosts[]) {
    Graph g = GraphNew(n + 2);
    Vertex floor = n;
    Vertex roof = n + 1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (isInRange(rocks[i], rocks[j], reach) && i != j) {
                Edge e1 = {i, j, energyCosts[rocks[j].colour]};
                Edge e2 = {j, i, energyCosts[rocks[i].colour]};
                GraphInsertEdge(g, e1, e2);
            }
        }
        if (rocks[i].row <= reach) {
            Edge e1 = {i, floor, 1};
            Edge e2 = {floor, i, energyCosts[rocks[i].colour]};
            GraphInsertEdge(g, e1, e2);
        }
        if (rocks[i].row >= (WallHeight(w) - reach)) {
            Edge e1 = {i, roof, 1};
            Edge e2 = {roof, i, energyCosts[rocks[i].colour]};
            GraphInsertEdge(g, e1, e2);
        }
    }
    return g;
}

// helper function to do the actual bfs searching. uses pred array
// to store predecessors of each vertex
// once end is found, crawls through the predecessor array and
// returns the count of vertices in the path.
static int bfs(Graph g, Wall w, int vertices, int path[]) {
    int start = vertices - 2;
    int end = vertices - 1;
    int *visited = calloc(vertices, sizeof(int));
    if (visited == NULL) {
        fprintf(stderr, "Could not allocate memory for visited.\n");
        exit(EXIT_FAILURE);
    }
    int *pred = malloc(vertices * sizeof(int));
    if (pred == NULL) {
        fprintf(stderr, "Could not allocate memory for pred.\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < vertices; i++) {
        pred[i] = -1;
    }
    Queue q = QueueNew();
    QueueEnqueue(q, start);
    bool found = false;
    while (!QueueIsEmpty(q) && !found) {
        Vertex v = QueueDequeue(q);
        if (visited[v]) continue;
        visited[v] = 1;
        for (Vertex w = 0; w < vertices; w++) {
            if ((GraphIsAdjacent(g, v, w) != 0.0) && !visited[w]) {
                if (w == end) {
                    pred[w] = v;
                    found = true;
                    break;
                }    
                if (pred[w] == -1) pred[w] = v;
                QueueEnqueue(q, w);
            }
        }
    }
    path[0] = end;
    int count = 0;
    if (pred[end] != -1) {
        for (int i = end; i != start; i = pred[i]) {
            path[count] = pred[i];
            count++;
        }
    }
    QueueFree(q);
    free(visited);
    free(pred);
    GraphFree(g);
    return count;
}

// converts the reversed path[] list containing index of vertices in reverse
// order. the indicies correspond to rocks in rocks[], so ignoring start and
// end indicies, crawl through path[] in reverse order and put the rocks
// we want into rockPath. returns count of rocks and rockPath if count != 0
// else returns {0, NULL}.
static struct path convertPath(int path[], struct rock rocks[], int index) {
    struct rock *rockPath = malloc(index * sizeof(struct rock));
    if (rockPath == NULL) {
        fprintf(stderr, "Could not allocate memory for rockPath.\n");
        exit(EXIT_FAILURE);
    }
    int count = 0;
    struct path p = {count, NULL};
    for (int i = index - 1; i >= 0; i--) {
        rockPath[count] = rocks[path[i]];
        count++;
    }
    if (count != 0) {
        p.numRocks = count;
        p.rocks = rockPath;
    }
    free(rocks);
    free(path);
    return p;
}

// Find shortest path to top using BFS search
struct path findShortestPath(Wall w, int reach, Colour colour) {
    struct path p = {0, NULL};
    struct rock *rocks = malloc(WallNumRocks(w) * sizeof(struct rock));
    if (rocks == NULL) {
        fprintf(stderr, "Could not allocate memory for rocks.\n");
        exit(EXIT_FAILURE);
    }
    int n = WallGetColouredRocksInRange(w, 0, 0, INT_MAX, colour, rocks);
    if (n == 0) {
        free(rocks);
        return p;
    } 
    // bfs is unweighted so these values are arbitrary
    int costs[4] = {1, 2, 3, 4}; 
    Graph g = getGraph(w, reach, n, rocks, costs);
    int *path = malloc(GraphNumVertices(g) * sizeof(int));
    if (path == NULL) {
        fprintf(stderr, "Could not allocate memory for path.\n");
        exit(EXIT_FAILURE);
    }
    int count = bfs(g, w, GraphNumVertices(g), path);
    if (count == 0) {
        free(path);
        free(rocks);
        return p;
    } 
    p = convertPath(path, rocks, count - 1);
    return p;
}

// helper to dijkstra. uses pred array
// to store predecessors of each vertex
// once end is found, crawls through the predecessor array and
// returns the count of vertices in the path.
// O(n^2)
static int dijkstra(Graph g, int start, int end, int path[]) {
    int vertices = GraphNumVertices(g);
    int *visited = calloc(GraphNumVertices(g), sizeof(int));
    if (visited == NULL) {
        fprintf(stderr, "Could not allocate memory for visited.\n");
        exit(EXIT_FAILURE);
    }
    int *dist = malloc(vertices * sizeof(int));
    if (dist == NULL) {
        fprintf(stderr, "Could not allocate memory for dist.\n");
        exit(EXIT_FAILURE);
    }
    int *pred = malloc(vertices * sizeof(int));
    if (pred == NULL) {
        fprintf(stderr, "Could not allocate memory for pred.\n");
        exit(EXIT_FAILURE);
    }
    int minIndex;
    int minDist;
    for (int i = 0; i < vertices; i++) {
        dist[i] = INT_MAX;
        pred[i] = -1;
    }
    dist[start] = 0;
    for (int i = 0; i < vertices - 1; i++) {
        minDist = INT_MAX;
        for (int j = 0; j < vertices; j++) {
            if (!visited[j] && dist[j] <= minDist) {
                minDist = dist[j];
                minIndex = j;
            }
        }
        visited[minIndex] = 1;
        for (int j = 0; j < vertices; j++) {
            int weight = GraphIsAdjacent(g, minIndex, j);
            if (!visited[j] && weight > 0 && dist[minIndex] != INT_MAX 
                && dist[minIndex] + weight < dist[j]) 
            {
                dist[j] = dist[minIndex] + weight;
                pred[j] = minIndex;
            }
        }
    }
    path[0] = end;
    int count = 0;
    if (pred[end] != -1) {
        for (int i = end; i != start; i = pred[i]) {
            path[count] = pred[i];
            count++;
        }
    }
    free(visited);
    free(pred);
    free(dist);
    GraphFree(g);
    return count;
}

// find cheapest path to top using dijkstra algorithm 
struct path findMinEnergyPath(Wall w, int reach, int energyCosts[NUM_COLOURS]) {
    struct path p = {0, NULL};
    struct rock *rocks = malloc(WallNumRocks(w) * sizeof(struct rock));
    if (rocks == NULL) {
        fprintf(stderr, "Could not allocate memory for rocks.\n");
        exit(EXIT_FAILURE);
    }
    int n = WallGetAllRocks(w, rocks);
    if (n == 0) {
        free(rocks);
        return p;
    } 
    Graph g = getGraph(w, reach, n, rocks, energyCosts);
    int *path = malloc(GraphNumVertices(g) * sizeof(int));
    if (path == NULL) {
        fprintf(stderr, "Could not allocate memory for path.\n");
        exit(EXIT_FAILURE);
    }
    int count = dijkstra(g, GraphNumVertices(g)-2, GraphNumVertices(g)-1, path);
    if (n == 0) {
        free(path);
        free(rocks);
        return p;
    } 
    p = convertPath(path, rocks, count - 1);
    return p;
}

struct path findMinTurnsPath(Wall w, int reach, int energyCosts[NUM_COLOURS],
                             int maxEnergy) {
    // TODO - Task 3
    struct path p = {0, NULL};
    return p;
}