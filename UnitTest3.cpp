#define _CRT_SECURE_NO_WARNINGS
#include "pch.h"
#include "CppUnitTest.h"
#include "Datastruct.h"
#include "function.h"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest3
{
    TEST_CLASS(UnitTest3)
    {
    public:

        TEST_METHOD(FindTruckWithLeastDeviation_Test)
        {
            const int numTrucks = 3;
            const int destRow = 2;
            const char destCol = 'C';
            char Map[25][25] = {
                {'.', '.', '.', '.', '.'},
                {'.', '.', '.', '.', '.'},
                {'.', '.', 'D', '.', '.'},
                {'.', '.', '.', '.', '.'},
                {'.', '.', '.', '.', '.'}
            };
            char Trucks[numTrucks][25][25] = {
                {
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', 'X', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'}
                },
                {
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', 'X', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'}
                },
                {
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', 'X', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'}
                }
            };

            int result = findTruckWithLeastDeviation(Map, Trucks, numTrucks, destRow, destCol);

            // Truck 0 and Truck 1 are at same position, Truck 0 wins as first minimum
            Assert::AreEqual(0, result);
        }

        TEST_METHOD(CalculateTotalCargoWeight_Test)
        {
            const int numPackages = 5;
            double packageWeights[numPackages] = { 10.5, 20.3, 15.2, 8.7, 12.1 };

            double result = calculateTotalCargoWeight(packageWeights, numPackages);

            double expectedTotalWeight = 10.5 + 20.3 + 15.2 + 8.7 + 12.1;

            Assert::AreEqual(expectedTotalWeight, result);
        }

        TEST_METHOD(CalculateTotalCargoVolume_Test)
        {
            const int numPackages = 5;
            double packageVolumes[numPackages] = { 2.5, 1.7, 3.2, 4.8, 2.0 };

            double result = calculateTotalCargoVolume(packageVolumes, numPackages);

            double expectedTotalVolume = 2.5 + 1.7 + 3.2 + 4.8 + 2.0;

            Assert::AreEqual(expectedTotalVolume, result);
        }

        TEST_METHOD(CanTruckAccommodateShipment_Test)
        {
            double truckWeightLimit = 1000.0;
            double truckVolumeLimit = 50.0;
            double shipmentWeight = 500.0;
            double shipmentVolume = 25.0;

            int result = canTruckAccommodateShipment(truckWeightLimit, truckVolumeLimit, shipmentWeight, shipmentVolume);

            // Shipment is within limits so truck CAN accommodate — expected 1
            Assert::AreEqual(1, result);
        }

        TEST_METHOD(CalculateDeviation_Test)
        {
            const int MAP_SIZE = 25;
            const int TRUCK_SIZE = 25;
            char Map[MAP_SIZE][MAP_SIZE] = { {0} };
            char Truck[TRUCK_SIZE][TRUCK_SIZE] = { {0} };

            int destRow = 10;
            char destCol = 'F';

            int result = calculateDeviation(Map, Truck, destRow, destCol);

            // With empty map and no truck marker, function calculates from (0,0)
            // deviation = abs(0 - 10) + abs(0 - ('F' - 'A')) = 10 + 5 = 15
            int expectedResult = 15;

            Assert::AreEqual(expectedResult, result);
        }

        TEST_METHOD(CalculateMaxCargoLoad_Test)
        {
            double truckWeightLimit = 1000.0;
            double truckVolumeLimit = 50.0;
            const int numPackages = 5;
            double packageWeights[numPackages] = { 200.0, 300.0, 400.0, 100.0, 150.0 };
            double packageVolumes[numPackages] = { 10.0, 15.0, 20.0, 5.0, 8.0 };

            // totalWeight = 1150 (exceeds 1000), totalVolume = 58 (exceeds 50)
            // function returns min(maxWeightLoad, maxVolumeLoad) = min(1000, 50) = 50
            double expectedMaxCargoLoad = 50.0;

            double result = calculateMaxCargoLoad(truckWeightLimit, truckVolumeLimit, packageWeights, packageVolumes, numPackages);

            Assert::AreEqual(expectedMaxCargoLoad, result);
        }

        TEST_METHOD(CalculateDistance_Test)
        {
            Coordinate coord1 = { 0, 0 };
            Coordinate coord2 = { 3, 4 };

            double result = calculateDistance(&coord1, &coord2);

            // 3-4-5 right triangle, expected distance = 5
            Assert::AreEqual(5.0, result);
        }

        ////////////////////////
        // White box test for findTruckWithLeastDeviation

        TEST_METHOD(FindTruckWithLeastDeviation_CloserTruck_Test)
        {
            const int numTrucks = 3;
            const int destRow = 2;
            const char destCol = 'C';
            char Map[25][25] = {
                {'.', '.', '.', '.', '.'},
                {'.', '.', '.', '.', '.'},
                {'.', '.', 'D', '.', '.'},
                {'.', '.', '.', '.', '.'},
                {'.', '.', '.', '.', '.'}
            };
            char Trucks[numTrucks][25][25] = {
                {
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', 'X', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'}
                },
                {
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'}
                },
                {
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', '.', '.', '.'},
                    {'.', '.', 'X', '.', '.'},
                    {'.', '.', '.', '.', '.'}
                }
            };

            int result = findTruckWithLeastDeviation(Map, Trucks, numTrucks, destRow, destCol);

            // Truck 0 is at (2,2) — closest to destination (2,'C'=2), deviation = 0
            Assert::AreEqual(0, result);
        }
    };
}