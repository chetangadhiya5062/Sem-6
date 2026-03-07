from collections import deque
import copy

GOAL = ((1, 2, 3), (4, 5, 6), (7, 8, 0))
MOVES = [(-1, 0), (1, 0), (0, -1), (0, 1)]

def to_tuple(board):
    return tuple(tuple(row) for row in board)

def find_blank(board):
    for i, row in enumerate(board):
        for j, val in enumerate(row):
            if val == 0:
                return i, j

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

def reconstruct_path(came_from, end):
    path = []
    while end is not None:
        path.append(end)
        end = came_from[end]
    return path[::-1]

def bfs_solve(start):
    start = to_tuple(start)
    if start == GOAL:
        return [start]
    came_from = {start: None}
    queue = deque([start])
    while queue:
        state = queue.popleft()
        for neighbor in get_neighbors(state):
            if neighbor not in came_from:
                came_from[neighbor] = state
                if neighbor == GOAL:
                    return reconstruct_path(came_from, neighbor)
                queue.append(neighbor)
    return None

def dfs_solve(start, depth_limit=30):
    start = to_tuple(start)
    stack = [(start, [start], {start})]
    while stack:
        state, path, visited = stack.pop()
        if state == GOAL:
            return path
        if len(path) >= depth_limit:
            continue
        for neighbor in get_neighbors(state):
            if neighbor not in visited:
                stack.append((neighbor, path + [neighbor], visited | {neighbor}))
    return None

def print_board(state):
    for row in state:
        print(list(row))
    print()

def show_solution(name, path):
    if path:
        print(f"{name} solved in {len(path) - 1} moves:")
        for step in path:
            print_board(step)
    else:
        print(f"{name}: No solution found.")


start = [[1, 2, 3],
         [4, 0, 6],
         [7, 5, 8]]

print("=" * 30)
print("BFS")
print("=" * 30)
show_solution("BFS", bfs_solve(start))

print("=" * 30)
print("DFS")
print("=" * 30)
show_solution("DFS", dfs_solve(start))
