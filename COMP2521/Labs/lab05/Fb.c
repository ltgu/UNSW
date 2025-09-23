// Implementation of the FriendBook ADT

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Fb.h"
#include "List.h"
#include "Map.h"
#include "Queue.h"

#define DEFAULT_CAPACITY 1 // DO NOT change this line

typedef struct adjNode *AdjList;
struct adjNode {
    int v;
    AdjList next;
};

// DO NOT modify this struct
struct fb {
    int numPeople;
    int capacity;

    char **names; // the id of a person is simply the index
                  // that contains their name in this array
    
    Map nameToId; // maps names to ids

    AdjList *adj; // adjacency lists, kept in increasing order
};

static void  increaseCapacity(Fb fb);
static char *myStrdup(char *s);
static int   nameToId(Fb fb, char *name);

static AdjList adjListInsert(AdjList l, int v);
static AdjList adjListDelete(AdjList l, int v);
static AdjList newAdjNode(int v);
static bool inAdjList(AdjList l, int v);
static void freeAdjList(AdjList l);
static bool checkRec(Fb fb, char *name, char *fof, int count, 
struct recommendation recs[]);
static void bubbleSort(struct recommendation recs[], int n);

////////////////////////////////////////////////////////////////////////

// Creates a new instance of FriendBook
Fb   FbNew(void) {
    Fb fb = malloc(sizeof(*fb));
    if (fb == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }

    fb->numPeople = 0;
    fb->capacity = DEFAULT_CAPACITY;
    
    fb->names = calloc(fb->capacity, sizeof(char *));
    if (fb->names == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    
    fb->nameToId = MapNew();

    fb->adj = calloc(fb->capacity, sizeof(AdjList));
    if (fb->adj == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }

    return fb;
}

void FbFree(Fb fb) {
    for (int i = 0; i < fb->capacity; i++) {
        freeAdjList(fb->adj[i]);
    }
    free(fb->adj);

    MapFree(fb->nameToId);

    for (int i = 0; i < fb->numPeople; i++) {
        free(fb->names[i]);
    }
    free(fb->names);
    
    free(fb);
}

int FbNumPeople(Fb fb) {
    return fb->numPeople;
}

bool FbAddPerson(Fb fb, char *name) {
    if (fb->numPeople == fb->capacity) {
        increaseCapacity(fb);
    }

    if (!MapContains(fb->nameToId, name)) {
        int id = fb->numPeople++;
        fb->names[id] = myStrdup(name);
        MapSet(fb->nameToId, name, id);
        return true;
    } else {
        return false;
    }
}

static void increaseCapacity(Fb fb) {
    int newCapacity = fb->capacity * 2;
    
    fb->names = realloc(fb->names, newCapacity * sizeof(char *));
    if (fb->names == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    for (int i = fb->capacity; i < newCapacity; i++) {
        fb->names[i] = NULL;
    }
    
    fb->adj = realloc(fb->adj, newCapacity * sizeof(AdjList));
    if (fb->adj == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    for (int i = fb->capacity; i < newCapacity; i++) {
        fb->adj[i] = NULL;
    }
    
    fb->capacity = newCapacity;
}

bool FbHasPerson(Fb fb, char *name) {
    return MapContains(fb->nameToId, name);
}

List FbGetPeople(Fb fb) {
    List l = ListNew();
    for (int id = 0; id < fb->numPeople; id++) {
        ListAppend(l, fb->names[id]);
    }
    return l;
}

bool FbFriend(Fb fb, char *name1, char *name2) {
    int id1 = nameToId(fb, name1);
    int id2 = nameToId(fb, name2);
    assert(id1 != id2);

    if (!inAdjList(fb->adj[id1], id2)) {
        fb->adj[id1] = adjListInsert(fb->adj[id1], id2);
        fb->adj[id2] = adjListInsert(fb->adj[id2], id1);
        return true;
    } else {
        return false;
    }
}

bool FbIsFriend(Fb fb, char *name1, char *name2) {
    int id1 = nameToId(fb, name1);
    int id2 = nameToId(fb, name2);
    return inAdjList(fb->adj[id1], id2);
}

int  FbNumFriends(Fb fb, char *name) {
    int id = nameToId(fb, name);
    
    int numFriends = 0;
    for (AdjList curr = fb->adj[id]; curr != NULL; curr = curr->next) {
        numFriends++;
    }
    return numFriends;
}

////////////////////////////////////////////////////////////////////////
// Your tasks

// helper to delete from adjList
static AdjList adjListDelete(AdjList l, int v) {
    AdjList prev = NULL;
    for (AdjList n = l; n != NULL; n = n->next) {
        if (n->v == v) {
            if (prev != NULL) {
                prev->next = n->next;
                free(n);
                return l;
            }
            else {
                l = n->next;
                free(n);
                return l;
            }
        }
        prev = n;
    }
    return l;
}

// O(n)
bool FbUnfriend(Fb fb, char *name1, char *name2) {
    if (FbIsFriend(fb, name1, name2)) {
        int id1 = nameToId(fb, name1);
        int id2 = nameToId(fb, name2);
        assert(id1 != id2);
        fb->adj[id1] = adjListDelete(fb->adj[id1], id2);
        fb->adj[id2] = adjListDelete(fb->adj[id2], id1);
        return true;
    } else {
        return false;
    }
}

// O(n)
List FbMutualFriends(Fb fb, char *name1, char *name2) {
    List l = ListNew();
    int id1 = nameToId(fb, name1);
    int id2 = nameToId(fb, name2);
    assert(id1 != id2);
    for (AdjList n = fb->adj[id2]; n != NULL; n = n->next) {
        if (inAdjList(fb->adj[id1], n->v)) {
            ListAppend(l, fb->names[n->v]);
        }
    }
    return l;
}

// simple bubblesort algorithm adapted COMP1521 22T2 lab03
// O(n^2)
static void bubbleSort(struct recommendation recs[], int n) {
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (int i = 1; i < n; i++) {
            int x = recs[i].numMutualFriends;
            int y = recs[i - 1].numMutualFriends;
            if (x > y) {
                struct recommendation temp = recs[i];
                recs[i] = recs[i - 1];
                recs[i - 1] = temp;
                swapped = true;
            }
        }
    }
}

// helper to check if recommendation already on list. if so, increment
// numMutualFriends else add to list
// O(n)
static bool checkRec(Fb fb, char *name, char *fof, int count, 
struct recommendation recs[]) {
    bool exists = false;
    for (int i = 0; i < count; i++) {
            if (recs[i].name == fof) {
                recs[i].numMutualFriends++;
                exists = true;
                count++;
                return false;
            }
    }
    if (!exists && !FbIsFriend(fb, name, fof)) {
        recs[count].name = fof;
        recs[count].numMutualFriends++;
        return true;
    }
    return false;
}

// O(n^3)
int FbFriendRecs1(Fb fb, char *name, struct recommendation recs[]) {
    int count = 0;
    int id = nameToId(fb, name);
    for (AdjList n = fb->adj[id]; n != NULL; n = n->next) {
        for (AdjList f = fb->adj[n->v]; f != NULL; f = f->next) {
            if (f->v != id) {
                bool inc = checkRec(fb, name, fb->names[f->v], count, recs);
                if (inc) count++;
            }
        }
    }
    if (recs[1].name != NULL) bubbleSort(recs, count);
    return count;
}

////////////////////////////////////////////////////////////////////////
// Optional task

List FbFriendRecs2(Fb fb, char *name) {
    // TODO: Complete this function
    List l = ListNew();
    return l;
}

////////////////////////////////////////////////////////////////////////
// Helper Functions

static char *myStrdup(char *s) {
    char *copy = malloc((strlen(s) + 1) * sizeof(char));
    if (copy == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    return strcpy(copy, s);
}

// Converts a name to an ID. Raises an error if the name doesn't exist.
static int nameToId(Fb fb, char *name) {
    if (!MapContains(fb->nameToId, name)) {
        fprintf(stderr, "error: person '%s' does not exist!\n", name);
        exit(EXIT_FAILURE);
    }
    return MapGet(fb->nameToId, name);
}

static AdjList adjListInsert(AdjList l, int v) {
    if (l == NULL || v < l->v) {
        AdjList new = newAdjNode(v);
        new->next = l;
        return new;
    } else if (v == l->v) {
        return l;
    } else {
        l->next = adjListInsert(l->next, v);
        return l;
    }
}

static AdjList newAdjNode(int v) {
    AdjList n = malloc(sizeof(*n));
    if (n == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    n->v = v;
    n->next = NULL;
    return n;
}

static bool inAdjList(AdjList l, int v) {
    for (AdjList n = l; n != NULL && n->v <= v; n = n->next) {
        if (n->v == v) {
            return true;
        }
    }
    return false;
}

static void freeAdjList(AdjList l) {
    AdjList n = l;
    while (n != NULL) {
        AdjList temp = n;
        n = n->next;
        free(temp);
    }
}

