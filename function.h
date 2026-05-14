#pragma once
#ifndef DELIVERY_FUNCTIONS_H
#define DELIVERY_FUNCTIONS_H











// Function to determine the truck with the least distance deviation from the destination
// Considers the routes of all trucks and calculates the deviation distance for each truck
// Returns the index of the truck with the least deviation distance
int findTruckWithLeastDeviation(char Map[25][25], char Trucks[3][25][25], int numTrucks, int destRow, char destCol);

// Function to calculate the total weight of cargo currently loaded on a truck
// Considers the weight of all packages loaded on the truck
// Returns the total weight of cargo loaded on the truck
double calculateTotalCargoWeight(double* packageWeights, int numPackages);

// Function to calculate the total volume of cargo currently loaded on a truck
// Considers the volume of all packages loaded on the truck
// Returns the total volume of cargo loaded on the truck
double calculateTotalCargoVolume(double* packageVolumes, int numPackages);

// Function to determine if a truck can accommodate a shipment based on weight and volume constraints
// Considers the weight and volume limits of the truck
// Returns 1 if the truck can accommodate the shipment, otherwise 0
int canTruckAccommodateShipment(double truckWeightLimit, double truckVolumeLimit, double shipmentWeight, double shipmentVolume);

/**
 * Calculates the deviation between the destination and each point on the truck's route.
 *
 * @param Map The map representing the delivery area.
 * @param Truck The truck's route.
 * @param destRow The row of the destination.
 * @param destCol The column of the destination.
 * @return The deviation calculated based on the Manhattan distance.
 */
int calculateDeviation(const char Map[25][25], const char Truck[25][25], int destRow, char destCol);








/**
 * Determine the nearest accessible pickup point to the current location of a truck.
 *
 * @param Map The map representing the delivery area.
 * @param Truck The current location and route of the truck.
 * @param pickupPoints An array of pickup points represented as coordinates (row, column).
 * @param numPickupPoints The number of pickup points available on the map.
 * @return The index of the nearest accessible pickup point in the pickupPoints array,
 *         or -1 if no accessible pickup points are found.
 */
int findNearestPickupPoint(const char Map[25][25], const char Truck[25][25], const struct Point pickupPoints[], int numPickupPoints);

/**
 * Determine the maximum cargo load a truck can accommodate without exceeding weight or volume limits.
 *
 * @param truckWeightLimit The maximum weight the truck can carry.
 * @param truckVolumeLimit The maximum volume the truck can carry.
 * @param packageWeights An array of weights of the packages to be loaded.
 * @param packageVolumes An array of volumes of the packages to be loaded.
 * @param numPackages The number of packages to be loaded.
 * @return The maximum cargo load the truck can accommodate without exceeding weight or volume limits.
 */
double calculateMaxCargoLoad(double truckWeightLimit, double truckVolumeLimit, const double packageWeights[], const double packageVolumes[], int numPackages);



#endif /* DELIVERY_FUNCTIONS_H */
