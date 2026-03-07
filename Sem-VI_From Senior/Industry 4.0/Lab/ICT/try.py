import tkinter as tk
from tkinter import messagebox
import numpy as np
import random

# Function to check if the board is valid
def is_valid(board, row, col, num):
    for i in range(9):
        if board[row][i] == num or board[i][col] == num:
            return False

    start_row, start_col = (row // 3) * 3, (col // 3) * 3
    for i in range(3):
        for j in range(3):
            if board[start_row + i][start_col + j] == num:
                return False
    return True

# Function to solve the Sudoku using backtracking
def solve_sudoku(board):
    empty = find_empty(board)
    if not empty:
        return True

    row, col = empty
    for num in range(1, 10):
        if is_valid(board, row, col, num):
            board[row][col] = num
            if solve_sudoku(board):
                return True
            board[row][col] = 0
    return False

# Function to find an empty cell in the board
def find_empty(board):
    for i in range(9):
        for j in range(9):
            if board[i][j] == 0:
                return (i, j)
    return None

# Function to generate a Sudoku puzzle with 65 pre-filled numbers
def generate_sudoku():
    board = np.zeros((9, 9), dtype=int)
    solve_sudoku(board)  # Generate a complete solved Sudoku first
    filled_positions = random.sample(range(81), 65)  # Pick 65 random positions to keep
    puzzle = np.zeros((9, 9), dtype=int)

    for pos in filled_positions:
        row, col = divmod(pos, 9)
        puzzle[row][col] = board[row][col]

    return puzzle

# UI class
class SudokuGame:
    def __init__(self, root):
        self.root = root
        self.root.title("Sudoku (Easy - 65 Numbers Pre-filled)")
        self.board = generate_sudoku()
        self.entries = [[None for _ in range(9)] for _ in range(9)]

        self.create_grid()
        self.create_buttons()

    def create_grid(self):
        for i in range(9):
            for j in range(9):
                entry = tk.Entry(self.root, width=3, font=('Arial', 18), justify="center")
                entry.grid(row=i, column=j, padx=3, pady=3, ipady=5)
                if self.board[i][j] != 0:
                    entry.insert(0, str(self.board[i][j]))
                    entry.config(state="disabled", disabledforeground="black")
                self.entries[i][j] = entry

    def create_buttons(self):
        check_button = tk.Button(self.root, text="Check Solution", font=("Arial", 14), command=self.check_solution)
        check_button.grid(row=10, column=3, columnspan=3, pady=10)

        reset_button = tk.Button(self.root, text="Reset", font=("Arial", 14), command=self.reset_board)
        reset_button.grid(row=11, column=3, columnspan=3, pady=5)

    def get_user_board(self):
        user_board = np.zeros((9, 9), dtype=int)
        for i in range(9):
            for j in range(9):
                val = self.entries[i][j].get()
                user_board[i][j] = int(val) if val.isdigit() else 0
        return user_board

    def check_solution(self):
        user_board = self.get_user_board()
        solved_board = np.copy(self.board)
        solve_sudoku(solved_board)
        if np.array_equal(user_board, solved_board):
            messagebox.showinfo("Success", "Congratulations! You solved the Sudoku!")
        else:
            messagebox.showwarning("Incorrect", "Oops! The solution is incorrect.")

    def reset_board(self):
        self.board = generate_sudoku()
        for i in range(9):
            for j in range(9):
                self.entries[i][j].config(state="normal")
                self.entries[i][j].delete(0, tk.END)
                if self.board[i][j] != 0:
                    self.entries[i][j].insert(0, str(self.board[i][j]))
                    self.entries[i][j].config(state="disabled", disabledforeground="black")

# Run the application
if __name__ == "__main__":
    root = tk.Tk()
    game = SudokuGame(root)
    root.mainloop()
