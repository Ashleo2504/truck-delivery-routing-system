#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "mapping.h"
#include "Datastruct.h"
#include "function.h"

#define TRUCK_WEIGHT_LIMIT 1000.0
#define TRUCK_VOLUME_LIMIT 50.0

const char* truckNames[] = { "Blue", "Green", "Yellow" };

int main(void)
{
    struct Map baseMap = populateMap();
    struct Route blueRoute   = getBlueRoute();
    struct Route greenRoute  = getGreenRoute();
    struct Route yellowRoute = getYellowRoute();

    struct Map routeMap = addRoute(&baseMap, &blueRoute);
    routeMap = addRoute(&routeMap, &greenRoute);
    routeMap = addRoute(&routeMap, &yellowRoute);

    printf("=== Seneca Delivery Routing System ===\n\n");
    printf("City Map (B=Blue route, G=Green route, Y=Yellow route, X=Building):\n\n");
    printMap(&routeMap, 1, 1);

    char again = 'Y';
    while (again == 'Y' || again == 'y') {
        printf("\n--- New Shipment ---\n");

        int destRow;
        char destColChar;
        printf("Destination (row 1-25, col A-Y, e.g. '10 F'): ");
        if (scanf("%d %c", &destRow, &destColChar) != 2) break;

        // Convert to 0-based internal coords
        int destRowIdx = destRow - 1;
        int destColIdx = destColChar - 'A';

        if (destRowIdx < 0 || destRowIdx >= 25 || destColIdx < 0 || destColIdx >= 25) {
            printf("Invalid destination. Row must be 1-25, column A-Y.\n");
            continue;
        }

        double shipWeight, shipVolume;
        printf("Shipment weight (kg, max %.0f): ", TRUCK_WEIGHT_LIMIT);
        scanf("%lf", &shipWeight);
        printf("Shipment volume (m3, max %.0f): ", TRUCK_VOLUME_LIMIT);
        scanf("%lf", &shipVolume);

        printf("\nChecking trucks...\n");

        struct Route* routes[3] = { &blueRoute, &greenRoute, &yellowRoute };
        int eligible[3];
        int anyEligible = 0;

        for (int i = 0; i < 3; i++) {
            eligible[i] = canTruckAccommodateShipment(
                TRUCK_WEIGHT_LIMIT, TRUCK_VOLUME_LIMIT, shipWeight, shipVolume);
            printf("  %-6s: %s\n", truckNames[i],
                eligible[i] ? "Available" : "Over capacity");
            if (eligible[i]) anyEligible = 1;
        }

        if (!anyEligible) {
            printf("No trucks can handle this shipment.\n");
        } else {
            // dest in internal 0-based col index
            struct Point dest;
            dest.row = destRowIdx;
            dest.col = (char)destColIdx;

            int bestTruck = -1;
            int bestDist  = 99999;
            struct Route bestPath = {{0}, 0, 0};

            for (int i = 0; i < 3; i++) {
                if (!eligible[i]) continue;
                int closestIdx = getClosestPoint(routes[i], dest);
                if (closestIdx < 0) continue;
                struct Point closestPt = routes[i]->points[closestIdx];
                struct Route path = shortestPath(&baseMap, closestPt, dest);
                if (path.numPoints > 0 && path.numPoints < bestDist) {
                    bestDist  = path.numPoints;
                    bestTruck = i;
                    bestPath  = path;
                }
            }

            if (bestTruck < 0) {
                printf("No valid path found to that destination.\n");
            } else {
                printf("\nAssigning to %s truck — %d steps to destination.\n",
                    truckNames[bestTruck], bestDist);

                struct Map deliveryMap = addRoute(&routeMap, &bestPath);
                printf("\nDelivery route to row %d, col %c (shown as P):\n\n",
                    destRow, destColChar);
                printMap(&deliveryMap, 1, 1);
            }
        }

        printf("\nProcess another shipment? (Y/N): ");
        scanf(" %c", &again);
    }

    printf("\nGoodbye!\n");
    return 0;
}
