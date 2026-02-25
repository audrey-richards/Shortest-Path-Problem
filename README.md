# Shortest Path Problem

A C++ program that finds the shortest route between cities near the University of North Alabama using Dijkstra's Algorithm. Edge weights represent average travel time in minutes between cities.

**Authors:** Neely Lovvorn & Audrey Richards | **Course:** CS 355-02

---

## Cities

| # | City | # | City |
|---|------|---|------|
| 0 | Florence | 4 | Killen |
| 1 | Muscle Shoals | 5 | Rogersville |
| 2 | Waterloo | 6 | Decatur |
| 3 | Saint Florian | 7 | Huntsville |

---

## How to Run

Enter the filename (`cities.txt` or `cities2.txt`), then choose a start and destination city by number. The program will output:
- The adjacency matrix of the graph
- Number of neighbors per city
- All directed connections
- The shortest route
- Estimated travel time in minutes

---

## Sample Test Cases

| Start | Destination | Shortest Route | Time (min) |
|-------|-------------|----------------|------------|
| 0 (Florence) | 7 (Huntsville) | Florence → Muscle Shoals → Decatur → Huntsville | 88 |
| 2 (Waterloo) | 6 (Decatur) | Waterloo → Florence → Muscle Shoals → Decatur | 93 |
| 4 (Killen) | 3 (Saint Florian) | Killen → Saint Florian | 12 |

---

## Files

- `main-17.cpp` — front-end user interaction
- `backEnd.cpp` — graph logic and Dijkstra's algorithm
- `cities.txt` — 8-city map of North Alabama
- `cities2.txt` — 4-city test map
