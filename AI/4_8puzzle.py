import copy

GOAL = [[1, 2, 3],
        [4, 5, 6],
        [7, 8, 0]]

MOVES = {
    'up':    (-1, 0),
    'down':  ( 1, 0),
    'left':  ( 0,-1),
    'right': ( 0, 1),
}

def find_blank(board):
    for i, row in enumerate(board):
        for j, val in enumerate(row):
            if val == 0:
                return i, j

def move_blank(board, direction):
    dr, dc = MOVES[direction]
    r, c = find_blank(board)
    nr, nc = r + dr, c + dc
    if 0 <= nr < 3 and 0 <= nc < 3:
        new_board = copy.deepcopy(board)
        new_board[r][c], new_board[nr][nc] = new_board[nr][nc], new_board[r][c]
        return new_board
    return None

def print_board(board):
    for row in board:
        print(row)
    print()

def is_goal(board):
    return board == GOAL


start = [[1, 2, 3],
         [4, 0, 6],
         [7, 5, 8]]

print("Start:")
print_board(start)

state = copy.deepcopy(start)
steps = ['down', 'right']

for step in steps:
    result = move_blank(state, step)
    if result:
        state = result
        print(f"After moving '{step}':")
        print_board(state)

print("Reached goal!" if is_goal(state) else "Not at goal yet.")
