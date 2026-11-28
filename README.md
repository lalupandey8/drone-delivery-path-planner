# Drone Delivery Path Planner (C)

## About the Project
A grid-based Drone Delivery Path Planner built in C as part of my B.Tech CSE (AI/ML) practice. It calculates an obstacle-free delivery path between a warehouse start point and a customer destination on a 2D grid.

## Key Features
- 2D grid map representation with obstacles (no-fly zones)
- Finds a valid shortest path from start to delivery target
- Displays step-by-step path coordinates and total distance/steps

## How to Compile and Run
```bash
gcc main.c -o drone_planner
./drone_planner
