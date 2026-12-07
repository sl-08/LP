# AI Lab – 62 C++ Practice Programs

This archive contains 62 independent `.cpp` files, numbered to match the practice sheet.

## Folder structure

- **01_Graph_Search** — 9 programs

- **02_Game_Playing** — 2 programs

- **03_AI_Planning** — 4 programs

- **04_CSP** — 11 programs

- **05_Genetic_Algorithm** — 12 programs

- **06_Particle_Swarm_Optimization** — 12 programs

- **07_Ant_Colony_Optimization** — 12 programs

## Coding style
- Standard C++ with `#include<iostream>` and `using namespace std;`
- Simple arrays, functions, loops and backtracking.
- Comments and hardcoded sample data where appropriate.
- Every file has its own `main()` and can be compiled independently.

## Compile and run
Example:
```bash
g++ Q10_Smart_Home_GSP.cpp -o program
./program
```

## Important notes
- The programs are standalone lab-practice demonstrations, not production systems.
- Problems involving large real-world datasets, images, maps, scheduling constraints or simulation inputs use small hardcoded sample data so the core algorithm can be practiced without external libraries.
- Some GA, PSO and ACO problems share the same core algorithm structure, with a problem-specific title, chromosome/particle/tour representation and sample objective. For an actual project deployment, the fitness/objective function and constraints must be replaced with the full real-world model.
- Q61 uses backtracking search; Q62 uses CSP-style backtracking with the stated faculty, student-group, slot and room constraints.
- Compile each `.cpp` separately. Do not compile all files into one executable because each file has its own `main()`.
