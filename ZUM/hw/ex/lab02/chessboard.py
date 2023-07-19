"""How to use knight to cover a rectangular chessboard"""
import re
import numpy as np

KNIGHT_MOVES = [(-1,2), (1,2), (2,1), (2,-1), (1,-2), (-1,-2), (-2, -1), (-2,1)]

def reverse(tuples):
    """reverse tuples"""
    new_tuples = tuples[::-1]
    return new_tuples

class Chess:
    """Chess class"""
    def __init__(self):
        self.board_size = 0
        self.init_loc = ()

    def in_range(self, loc):
        """check if in range"""
        return 0 <= loc[0] < self.board_size and 0 <= loc[1] < self.board_size

    def get_coordinates(self):
        """get coordinates"""
        loc = input("Enter coordinates 'x y': ")
        extract_digit = re.findall(r'\d+', loc)
        self.init_loc = (int(extract_digit[0]), int(extract_digit[1]))

    def get_input(self):
        """get matrix size and initial position"""
        self.board_size = int(input("Enter board dimension (a positive integer): "))
        if self.board_size < 0:
            print("Wrong input!")
            return False
        self.get_coordinates()
        print(self.init_loc)
        if not self.in_range(self.init_loc):
            print("Out of range!")
            return False
        return True

    def rec_solve(self, curr_loc):
        """mark where the knight has been"""
        if not self.in_range(curr_loc) or self.board[curr_loc] == 1:
            return
        self.board[curr_loc] = 1
        print("VISITED: ", curr_loc)
        print(self.board, "\n")
        for direction in KNIGHT_MOVES:
            move = tuple(map(lambda i, j: i + j, curr_loc, direction))
            if self.in_range(move):
                self.rec_solve(move)


    def solve(self):
        """create a matrix"""
        self.board = np.zeros(shape=(self.board_size, self.board_size))
        self.board[self.init_loc] = 1
        print(self.board, "\n")
        for direction in KNIGHT_MOVES:
            move = tuple(map(lambda i, j: i + j, self.init_loc, direction))
            if self.in_range(move):
                self.rec_solve(move)
        print("RESULT\n")
        print(self.board, "\n")
        visited = np.count_nonzero(self.board)
        print("The number of visited squares:", visited)
        print("The number of not visited squares:", self.board.size - visited)

c = Chess()
if c.get_input():
    c.solve()
