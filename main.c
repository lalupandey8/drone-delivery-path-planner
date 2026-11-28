#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

typedef struct {
    int id;
    double weight;
    int priority; 
    int delivered; 
} Package;

double** allocateCoordinates(int n);
void freeCoordinates(double** coords, int n);
double calculateDistance(double x1, double y1, double x2, double y2);
int findNextPackage(Package* pkgs, double** coords, int n, double currX, double currY, double remCapacity);
void simulateDelivery(Package* pkgs, double** coords, int n, double maxCapacity, double speed, double fuelRate);

int main() {
    int n;
    double maxCapacity, speed, fuelRate;

    printf("=== DRONE DELIVERY PATH PLANNER ===\n");
    printf("Enter drone max payload capacity (kg): ");
    scanf("%lf", &maxCapacity);
    printf("Enter drone average speed (km/h): ");
    scanf("%lf", &speed);
    printf("Enter fuel/battery consumption rate (units/km): ");
    scanf("%lf", &fuelRate);

    printf("\nEnter number of packages: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("No packages to deliver.\n");
        return 0;
    }

    Package* pkgs = (Package*)malloc(n * sizeof(Package));
    double** coords = allocateCoordinates(n);

    if (pkgs == NULL || coords == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        pkgs[i].id = i + 1;
        pkgs[i].delivered = 0;
        printf("\n--- Package %d ---\n", pkgs[i].id);
        printf("Coordinates (x y in km): ");
        scanf("%lf %lf", &coords[i][0], &coords[i][1]);
        printf("Weight (kg): ");
        scanf("%lf", &pkgs[i].weight);
        printf("Priority (1=High, 2=Med, 3=Low): ");
        scanf("%d", &pkgs[i].priority);

        if (pkgs[i].weight > maxCapacity) {
            printf("WARNING: Package %d exceeds drone max capacity and will be skipped!\n", pkgs[i].id);
            pkgs[i].delivered = -1; 
        }
    }

    simulateDelivery(pkgs, coords, n, maxCapacity, speed, fuelRate);

    freeCoordinates(coords, n);
    free(pkgs);

    return 0;
}

double** allocateCoordinates(int n) {
    double** arr = (double**)malloc(n * sizeof(double*));
    if (arr == NULL) return NULL;
    for (int i = 0; i < n; i++) {
        arr[i] = (double*)malloc(2 * sizeof(double));
        if (arr[i] == NULL) return NULL;
    }
    return arr;
}

void freeCoordinates(double** coords, int n) {
    for (int i = 0; i < n; i++) {
        free(coords[i]);
    }
    free(coords);
}

double calculateDistance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

int findNextPackage(Package* pkgs, double** coords, int n, double currX, double currY, double remCapacity) {
    int bestIdx = -1;
    int bestPriority = 999;
    double minDist = DBL_MAX;

    for (int i = 0; i < n; i++) {
        if (pkgs[i].delivered == 0 && pkgs[i].weight <= remCapacity) {
            double dist = calculateDistance(currX, currY, coords[i][0], coords[i][1]);

            if (pkgs[i].priority < bestPriority ||
               (pkgs[i].priority == bestPriority && dist < minDist)) {
                bestPriority = pkgs[i].priority;
                minDist = dist;
                bestIdx = i;
            }
        }
    }
    return bestIdx;
}

void simulateDelivery(Package* pkgs, double** coords, int n, double maxCapacity, double speed, double fuelRate) {
    int remaining = 0;
    for (int i = 0; i < n; i++) {
        if (pkgs[i].delivered == 0) remaining++;
    }

    double totalDistance = 0.0;
    int tripNumber = 1;

    printf("\n=========================================\n");
    printf("       DRONE DELIVERY SIMULATION         \n");
    printf("=========================================\n");

    while (remaining > 0) {
        double currX = 0.0, currY = 0.0; // Start at Depot (0, 0)
        double remCapacity = maxCapacity;
        double tripDistance = 0.0;

        printf("\n[Trip %d] Departing Depot (0.0, 0.0) | Payload Available: %.2f kg\n", tripNumber, remCapacity);

        while (1) {
            int nextIdx = findNextPackage(pkgs, coords, n, currX, currY, remCapacity);
            if (nextIdx == -1) break; // No more packages fit in this trip

            double legDist = calculateDistance(currX, currY, coords[nextIdx][0], coords[nextIdx][1]);
            tripDistance += legDist;
            currX = coords[nextIdx][0];
            currY = coords[nextIdx][1];
            remCapacity -= pkgs[nextIdx].weight;
            pkgs[nextIdx].delivered = 1;
            remaining--;

            printf("  -> Delivered Package #%d [Priority %d, %.2f kg] at (%.2f, %.2f) | Leg Dist: %.2f km\n",
                   pkgs[nextIdx].id, pkgs[nextIdx].priority, pkgs[nextIdx].weight, currX, currY, legDist);
        }

        double returnDist = calculateDistance(currX, currY, 0.0, 0.0);
        tripDistance += returnDist;
        totalDistance += tripDistance;

        printf("  <- Returning to Depot (0.0, 0.0) | Return Dist: %.2f km | Trip Total: %.2f km\n",
               returnDist, tripDistance);
        tripNumber++;
    }

    double totalFlightTime = (totalDistance / speed) * 60.0; // in minutes
    double totalFuelUsed = totalDistance * fuelRate;

    printf("\n=========================================\n");
    printf("         FINAL LOGISTICS REPORT          \n");
    printf("=========================================\n");
    printf("Total Trips Completed : %d\n", tripNumber - 1);
    printf("Total Flight Distance : %.2f km\n", totalDistance);
    printf("Estimated Flight Time : %.2f minutes (%.2f hours)\n", totalFlightTime, totalDistance / speed);
    printf("Estimated Fuel/Energy : %.2f units\n", totalFuelUsed);
    printf("=========================================\n");
}