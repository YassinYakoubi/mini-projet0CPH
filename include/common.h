#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

// Cell types in the warehouse grid
typedef enum {
    CELL_EMPTY = 0,
    CELL_OBSTACLE = 1,
    CELL_ROBOT = 2
} CellType;

// Robot states during simulation
typedef enum {
    ROBOT_EN_ROUTE = 0,
    ROBOT_ARRIVE = 1,
    ROBOT_BLOQUE = 2
} RobotState;

// Direction enumeration for movements (0: None, 1: Up, 2: Down, 3: Left, 4: Right)
typedef enum {
    DIR_NONE = 0,
    DIR_UP = 1,
    DIR_DOWN = 2,
    DIR_LEFT = 3,
    DIR_RIGHT = 4
} Direction;

// Position structure
typedef struct {
    int x; // Row
    int y; // Col
} Position;

#endif // COMMON_H
