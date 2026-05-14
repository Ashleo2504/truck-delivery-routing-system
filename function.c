#include <stdio.h>
#include <math.h>
#include "Datastruct.h"
#include "function.h"


/*
    Function: findTruckWithLeastDeviation

    Description:
    This function finds the index of the truck from the array of trucks with the least deviation
    from the destination on the map. It calculates the deviation for each truck by calling the
    calculateDeviation function and returns the index of the truck with the minimum deviation.

    Parameters:
    - Map: A 2D array representing the map.
    - Trucks: A 3D array representing the trucks and their locations.
    - numTrucks: The number of trucks available.
    - destRow: The row of the destination on the map.
    - destCol: The column of the destination on the map.

    Returns:
    An integer representing the index of the truck with the least deviation from the destination.
*/
int findTruckWithLeastDeviation(char Map[25][25], char Trucks[3][25][25], int numTrucks, int destRow, char destCol) {
    int minDeviation = calculateDeviation(Map, Trucks[0], destRow, destCol);
    int minDeviationIndex = 0;

    // Loop through each truck to find the one with the minimum deviation
    for (int i = 1; i < numTrucks; i++) {
        int deviation = calculateDeviation(Map, Trucks[i], destRow, destCol);
        if (deviation < minDeviation) {
            minDeviation = deviation;
            minDeviationIndex = i;
        }
    }

    return minDeviationIndex;
}

/*
    Function: calculateTotalCargoWeight

    Description:
    This function calculates the total weight of the cargo given an array of package weights.

    Parameters:
    - packageWeights: An array of doubles representing the weights of the packages.
    - numPackages: The number of packages.

    Returns:
    A double representing the total weight of the cargo.
*/
    double calculateTotalCargoWeight(double* packageWeights, int numPackages) {
        double totalWeight = 0.0;
        for (int i = 0; i < numPackages; i++) {
            totalWeight += packageWeights[i];
        }
        return totalWeight;
    }

/*
    Function: calculateTotalCargoVolume

    Description:
    This function calculates the total volume of the cargo given an array of package volumes.

    Parameters:
    - packageVolumes: An array of doubles representing the volumes of the packages.
    - numPackages: The number of packages.

    Returns:
    A double representing the total volume of the cargo.
*/
double calculateTotalCargoVolume(double* packageVolumes, int numPackages) {
    double totalVolume = 0.0;
    for (int i = 0; i < numPackages; i++) {
        totalVolume += packageVolumes[i];
    }
    return totalVolume;
}

/*
    Function: canTruckAccommodateShipment

    Description:
    This function checks if a truck can accommodate a given shipment based on weight and volume limits.

    Parameters:
    - truckWeightLimit: The weight limit of the truck.
    - truckVolumeLimit: The volume limit of the truck.
    - shipmentWeight: The weight of the shipment.
    - shipmentVolume: The volume of the shipment.

    Returns:
    1 if the truck can accommodate the shipment, 0 otherwise.
*/
int canTruckAccommodateShipment(double truckWeightLimit, double truckVolumeLimit, double shipmentWeight, double shipmentVolume) {
    return (truckWeightLimit >= shipmentWeight && truckVolumeLimit >= shipmentVolume) ? 1 : 0;
}

/*
    Function: calculateDeviation

    Description:
    This function calculates the deviation between the position of a truck and a destination on the map.

    Parameters:
    - Map: A 2D array representing the map.
    - Truck: A 2D array representing the current position of the truck.
    - destRow: The row of the destination on the map.
    - destCol: The column of the destination on the map.

    Returns:
    An integer representing the deviation between the truck's position and the destination.
*/
int calculateDeviation(const char Map[25][25], const char Truck[25][25], int destRow, char destCol) {
    int deviation = 0;
    int truckRow = 0;
    int truckCol = 0;

    // Find the position of the truck on the map
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 25; j++) {
            if (Truck[i][j] == 'T') {
                truckRow = i;
                truckCol = j;
                break;
            }
        }
    }

    // Calculate the deviation between the truck's position and the destination
    deviation = abs(truckRow - destRow) + abs(truckCol - (destCol - 'A'));
    return deviation;
}









/////////////////




double calculateMaxCargoLoad(double truckWeightLimit, double truckVolumeLimit, const double packageWeights[], const double packageVolumes[], int numPackages) {
    double totalWeight = 0.0;
    double totalVolume = 0.0;

    // Calculate total weight and volume of packages
    for (int i = 0; i < numPackages; ++i) {
        totalWeight += packageWeights[i];
        totalVolume += packageVolumes[i];
    }

    // Calculate maximum cargo load based on weight and volume limits
    double maxWeightLoad = (truckWeightLimit < totalWeight) ? truckWeightLimit : totalWeight;
    double maxVolumeLoad = (truckVolumeLimit < totalVolume) ? truckVolumeLimit : totalVolume;

    // Return the minimum of the weight and volume limits
    return (maxWeightLoad < maxVolumeLoad) ? maxWeightLoad : maxVolumeLoad;
}




double calculateDistance(const Coordinate* coord1, const Coordinate* coord2) {
    // Calculate the squared difference in row and column
    int rowDiff = coord2->row - coord1->row;
    int columnDiff = coord2->column - coord1->column;

    // Calculate the squared Euclidean distance
    double distanceSquared = rowDiff * rowDiff + columnDiff * columnDiff;

    // Return the square root of the squared distance to get the actual Euclidean distance
    return sqrt(distanceSquared);
}
