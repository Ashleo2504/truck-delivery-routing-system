#pragma once
#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <stdlib.h>

// Define a struct to represent a coordinate on the city grid
typedef struct {
    int row;
    char column;
} Coordinate;

// Define a struct to represent a shipment
typedef struct {
    int weight;             // Weight of the shipment in kilograms
    double boxSize;         // Size of the box required in cubic meters
    Coordinate destination; // Destination of the shipment
} Shipment;

// Define a struct to represent a truck
typedef struct {
    int weightCapacity;         // Maximum weight the truck can carry
    double volumeCapacity;      // Maximum volume the truck can carry
    int currentWeight;          // Current weight of the truck
    double currentVolume;       // Current volume of the truck
    Coordinate* route;          // Route of the truck
    size_t routeSize;           // Size of the route array
    Coordinate currentLocation; // Current location of the truck
} Truck;

// Define a struct to represent a building
typedef struct {
    Coordinate location; // Location of the building
} Building;

// Define a struct to represent a path segment
typedef struct {
    Coordinate start; // Start coordinate of the path segment
    Coordinate end;   // End coordinate of the path segment
} PathSegment;

// Define a struct to represent a diversion path
typedef struct {
    Coordinate* path; // Array of coordinates representing the diversion path
    size_t pathSize;  // Size of the path array
} DiversionPath;


#endif