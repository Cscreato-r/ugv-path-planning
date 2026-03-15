This project implements A* search to find the shortest collision-free path for an
Unmanned Ground Vehicle (UGV) on a 70x70 grid with known obstacles. Obstacles are
generated randomly at three selectable density levels. The program reports the
final path, path length, nodes expanded, computation time, and success/failure.

Files:
- astar_ugv.c
- README.md
- UGV_Path_Planning_Assignment.docx

How to compile:
gcc astar_ugv.c

How to run:
./a.out

Input (interactive prompts):
- Enter obstacle density: 1 (low), 2 (medium), 3 (high)
- Enter start row and column: two integers between 0 and 69 (space separated)
- Enter goal row and column: two integers between 0 and 69 (space separated)



Notes:
- Movement allowed: up, down, left, right (cost = 1 per move).
- Heuristic used: Manhattan distance.
- Outputs include the grid with path ('.' free, '#' obstacle, 'S' start, 'G' goal, '*' path),
  path length (number of moves), nodes expanded, and CPU time (seconds).


