"""Topic  : Solving N-Queens problem using Hill-Climbing algorithm
   Author : neumalev
   Version: 1.0"""
import copy as cp
import random as rand
import numpy as np

def generate_board() -> np.array:
    """Get board size and generate board with queens on diagonal"""
    board_size = int(input("Get board size:"))
    if board_size < 1:
        raise Exception("Board dimension is not valid!")
    board = np.eye(board_size)
    return board

def shuffle_row(original_row: int, start: int, end: int) -> int:
    """Return one row to swap with a given row from a given interval"""
    while True:
        new_row = rand.randint(start, end)
        if original_row != new_row:
            return new_row

def swap_row(board: np.array, row1: int, row2: int) -> np.array:
    """Swap two given rows"""
    board[row1], board[row2] = cp.deepcopy(board[row2]), cp.deepcopy(board[row1])
    return board

def shuffle_board(board: np.array) -> None:
    """Shuffle queen's positions"""
    for row1 in range(board.shape[0]//2):
        row2 = shuffle_row(row1, 0, board.shape[0]-1)
        board = swap_row(board, row1, row2)

def find_queen(row: np.array) -> None:
    """Return column of the queen's position in a given row"""
    for i in range(row.shape[0]):
        if row[i] == 1:
            return i
    raise Exception("No queen in a row!")

def queen_collision(board, row, column):
    """Check the number of queen collisions with one queen.
       Since the queens were in the diagonal and only rows
       are swapped, only diagonals collisions are checked."""
    collisions = 0
    # print(f"Current queen position: {row} {column}")
    # UP LEFT
    for i, j in zip(range(row, -1, -1), range(column, -1, -1)):
        if board[i][j] == 1 and row != i and column != j:
            collisions += 1
    # DOWN LEFT
    for i, j in zip(range(row, board.shape[0], 1), range(column, -1, -1)):
        if board[i][j] == 1 and row != i and column != j:
            collisions += 1
    # UP RIGHT
    for i, j in zip(range(row, -1, -1), range(column, board.shape[0], 1)):
        if board[i][j] == 1 and row != i and column != j:
            collisions += 1
    # DOWN RIGHT
    for i, j in zip(range(row, board.shape[0], 1), range(column, board.shape[0], 1)):
        if board[i][j] == 1 and row != i and column != j:
            collisions += 1
    return collisions

def evaluation(board):
    """Evaluate function that counts all collisions on the board"""
    collisions = 0
    # check collision for each queen
    for row in range(board.shape[0]):
        col = find_queen(board[row])
        collisions += queen_collision(board, row, col)
    return collisions

MAX_ITER = 1000000

def solve(board):
    """Solve N-Queen problem using Hill-Climbing algorithm.
       The algorithm will stop after 1000000 iterations either
       the solution does not exist or it runs out of iteration."""
    curr_eval = evaluation(board)
    prev_eval = curr_eval
    rep_eval = 0
    max_iter = 0
    print(f"number of collision: {curr_eval}")

    while prev_eval != 0:
        max_iter += 1
        row1 = rand.randint(0, board.shape[0]-2)
        # select only half number of rows
        row2 = shuffle_row(row1, row1+1, min(row1+board.shape[0]//2+1, board.shape[0]-1))
        swap_row(board, row1, row2)
        curr_eval = evaluation(board)

        if curr_eval < prev_eval:
            print(f"number of collision: {curr_eval}")
            prev_eval = curr_eval
            rep_eval = 0
        else: # return back the rows if the curr eval do not improve
            swap_row(board, row1=row2, row2=row1)
            # if prev_eval == curr_eval:
            rep_eval = rep_eval + 1

        if rep_eval > 100:
            shuffle_board(board)
            rep_eval = 0
            prev_eval = evaluation(board)
            print("RESET")

        if max_iter > MAX_ITER:
            print("The algorithm did not find a suitable positioning for the queens :-(!")
            break

# ansi colors
RESET          = "\u001b[0m"
RED            = "\u001b[31m"
BACK_BLACK     = "\u001b[40m"
BACK_WHITE     = "\u001b[107m"
BOLD           = "\033[1;31;40m"

def print_board(board):
    """Print board"""
    # print(board)
    board_str = ""
    for i in range(board.shape[0]):
        for j in range(board.shape[0]):
            if (i+j) % 2 == 0 and board[i][j] == 1:
                board_str += f"{BOLD}{BACK_WHITE}{RED}X{RESET}"
            if (i+j) % 2 == 0 and board[i][j] == 0:
                board_str += f"{BACK_WHITE} {RESET}"
            if (i+j) % 2 == 1 and board[i][j] == 1:
                board_str += f"{BOLD}{BACK_BLACK}{RED}X{RESET}"
            if (i+j) % 2 == 1 and board[i][j] == 0:
                board_str += f"{BACK_BLACK} {RESET}"
        board_str += "\n"
    print(board_str)

def main():
    """main"""
    board = generate_board()
    shuffle_board(board)
    solve(board)
    print("\nFinal chessboard\n")
    print_board(board)

main()
