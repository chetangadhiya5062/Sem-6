import heapq
import copy

GOAL = ((1, 2, 3), (4, 5, 6), (7, 8, 0))
GOAL_POS = {val: (r, c) for r, row in enumerate(GOAL) for c, val in enumerate(row)}
MOVES = [(-1, 0), (1, 0), (0, -1), (0, 1)]

def to_tuple(board):
    return tuple(tuple(row) for row in board)

def find_blank(board):
    for i, row in enumerate(board):
        for j, val in enumerate(row):
            if val == 0:
                return i, j

def manhattan_distance(state):
    total = 0
    for r, row in enumerate(state):
        for c, val in enumerate(row):
            if val != 0:
                gr, gc = GOAL_POS[val]
                total += abs(r - gr) + abs(c - gc)
    return total

def get_neighbors(state):
    board = [list(row) for row in state]
    r, c = find_blank(board)
    neighbors = []
    for dr, dc in MOVES:
        nr, nc = r + dr, c + dc
        if 0 <= nr < 3 and 0 <= nc < 3:
            new_board = copy.deepcopy(board)
            new_board[r][c], new_board[nr][nc] = new_board[nr][nc], new_board[r][c]
            neighbors.append(to_tuple(new_board))
    return neighbors

def astar_solve(start):
    start = to_tuple(start)
    h = manhattan_distance(start)
    heap = [(h, 0, start)]
    came_from = {start: None}
    cost_so_far = {start: 0}

    while heap:
        _, g, state = heapq.heappop(heap)

        if state == GOAL:
            path = []
            while state is not None:
                path.append(state)
                state = came_from[state]
            return path[::-1]

        for neighbor in get_neighbors(state):
            new_cost = g + 1
            if neighbor not in cost_so_far or new_cost < cost_so_far[neighbor]:
                cost_so_far[neighbor] = new_cost
                priority = new_cost + manhattan_distance(neighbor)
                heapq.heappush(heap, (priority, new_cost, neighbor))
                came_from[neighbor] = state

    return None

def print_board(state):
    for row in state:
        print(list(row))
    print()


start = [[1, 2, 3],
         [4, 0, 6],
         [7, 5, 8]]

path = astar_solve(start)

if path:
    print(f"A* solved in {len(path) - 1} moves:\n")
    for step in path:
        print_board(step)
else:
    print("No solution found.")
