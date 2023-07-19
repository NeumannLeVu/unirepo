"""
This module handles the current game state of the game.
"""

from typing import Optional
from copy import deepcopy
import numpy as np


class Move:
    """
    This class is used to handle the player moves.
    Store both the starting and target position for each moves.
    Store both the moved and captured piece.
    Check pawn promotion.
    Check possible en passant move.
    Check possible castle move.
    Print my chess notation.
    """

    # help with notation
    # convert array rows to ranks and columns to files
    row_to_rank = {0: "8", 1: "7", 2: "6",
                   3: "5", 4: "4", 5: "3", 6: "2", 7: "1"}
    col_to_file = {0: "a", 1: "b", 2: "c",
                   3: "d", 4: "e", 5: "f", 6: "g", 7: "h"}

    def __init__(
        self,
        starting_position: tuple,
        target_position: tuple,
        board: np.array,
        en_passant: Optional[bool] = False,
        castle: Optional[bool] = False,
        k_s: Optional[bool] = True,
    ):
        """
        This method initializes all class variables.

        -----
        Param
            `starting_position` :
            `target_position` :
            `board` : array of the current pieces
            `en_passant` : a flag if this move is an en passant
            `castle` : a flag if this move is a castling move
            `k_s` : a flag if this move is king's side castling
        Return
            None
        """
        self.start = starting_position
        self.target = target_position
        self.piece_moved = board[self.start[0], self.start[1]]
        self.piece_captured = board[self.target[0], self.target[1]]

        self.pawn_promotion = (
            self.piece_moved == "wP"
            and self.target[0] == 0
            or self.piece_moved == "bP"
            and self.target[0] == 7
        )

        if en_passant:
            self.piece_captured = "bP" if self.piece_moved == "wP" else "wP"
        self.en_passant = en_passant

        self.castle = castle
        self.castle_king_side = k_s

    def __eq__(self, other) -> bool:
        """
        This method compares two Move classes by their starting and target position.

        -----
        Param
            `other` : the instance to compare with self
        Return
            True if equal else False
        """
        if isinstance(other, Move):
            return self.start == other.start and self.target == other.target
        return False

    def get_notation(self) -> str:
        """
        This method creates my chess notation for debugging purposes.
        It works like as following:
            : piece_moved start target piece_captured
            : O-O - king's side castling
            : O-O-O - queen's side castling
            : P->Q - pawn promotion
        Return
            a string of my chess notation
        """
        piece_moved = f"{self.piece_moved} {self.get_rank_n_file(*self.start)} "
        piece_captured = f"{self.get_rank_n_file(*self.target)} {self.piece_captured}"
        pawn_promotion = " P->Q" if self.pawn_promotion else ""
        if self.castle and self.castle_king_side:
            return f"{self.piece_moved} O-O"
        if self.castle:
            return f"{self.piece_moved} O-O-O"
        return piece_moved + piece_captured + pawn_promotion

    def get_rank_n_file(self, row: int, col: int) -> str:
        """
        This method converts an array rows and columns
        to chess like notation as files(columns) and ranks(rows).
        -----
        Param
            `row` : array row
            `col` : array column
        Return
            a string of converted to chess notation
        """
        return self.col_to_file[col] + self.row_to_rank[row]


class CastleRules:
    """
    This class is used to store the castling moves.
    """

    def __init__(self, wks: bool, wqs: bool, bks: bool, bqs: bool) -> None:
        """
        This method initializes the castling rules.

        -----
        Param
            `wks` : the castling rights for white king's side
            `wqs` : the castling rights for white queen's side
            `bks` : the castling rights for black king's side
            `bqs` : the castling rights for black queen's side
        Return
            None
        """
        self.wks = wks
        self.wqs = wqs
        self.bks = bks
        self.bqs = bqs


class GameState:
    """
    This class is used to store the current information about the game.
    Store the current position of every pieces.
    Store the kings positions.
    Store all the previous moves.
    Check if there is checkmate or stalemate.
    Check the player's turn.
    Check possible en passant position and stores it.
    Check the current castle rules and store it.
    """

    def __init__(self, init_board: np.array) -> None:
        """
        This method initializes all class variables.

        -----
        Param
            `init_board` : array of chess pieces represented as string,\
                the first char is for colour (w - white, b - black),\
                the second char is for piece\
                (P - pawn, R - rook, N - knight, B - bishop, Q - queen, K - king)
        Return
            None
        """
        self.board = np.array(init_board)
        self.wk_pos = (7, 4)
        self.bk_pos = (0, 4)
        self.move_log = []

        self.curr_en_passant = ()
        self.en_passant_log = [self.curr_en_passant]
        self.curr_castle = CastleRules(True, True, True, True)
        # since classes are mutable, we have create the same instance
        self.castle_log = [deepcopy(self.curr_castle)]

        self.checkmate = False
        self.stalemate = False
        self.white_turn = True

    def update_castle(self, move: Move) -> None:
        """
        This method updates the current castle rights.
        If the player moves by the king or the rook from their initial position
        he will then loose the right to castle.
        -----
        Param
            `move` : class Move that handles the player move
        Return
            None
        """
        if move.piece_moved == "wK":
            self.curr_castle.wks, self.curr_castle.wqs = False, False
        if move.piece_moved == "bK":
            self.curr_castle.bks, self.curr_castle.bqs = False, False

        if move.piece_moved[1] == "R":
            self.curr_castle.wqs = (
                not (move.piece_moved[0] == "w" and move.start == (7, 0))
                and self.curr_castle.wqs
            )
            self.curr_castle.wks = (
                not (move.piece_moved[0] == "w" and move.start == (7, 7))
                and self.curr_castle.wks
            )
            self.curr_castle.bqs = (
                not (move.piece_moved[0] == "b" and move.start == (0, 0))
                and self.curr_castle.bqs
            )
            self.curr_castle.bks = (
                not (move.piece_moved[0] == "b" and move.start == (0, 7))
                and self.curr_castle.bks
            )

    def update_position(self, move: Move, notation: Optional[bool] = True) -> None:
        """
        This method updates the current game state done by a player move.

        -----
        Param
            `move` : class Move that handles the player move
            `notation` : a flag whether to print out the move notation
        Return
            None
        """
        # the position left will always be an empty square
        self.board[move.start[0], move.start[1]] = "--"
        self.board[move.target[0], move.target[1]] = move.piece_moved
        self.move_log.append(move)

        if move.piece_moved == "wK":
            self.wk_pos = (move.target[0], move.target[1])
        if move.piece_moved == "bK":
            self.bk_pos = (move.target[0], move.target[1])
        self.white_turn = not self.white_turn

        if move.pawn_promotion:
            self.board[move.target[0], move.target[1]
                       ] = move.piece_moved[0] + "Q"

        if move.en_passant:
            self.board[move.start[0], move.target[1]] = "--"  # delete the pawn

        # update en passant position, one rank bellow the moved piece
        if move.piece_moved[1] == "P" and abs(move.start[0] - move.target[0]) == 2:
            self.curr_en_passant = (
                (move.start[0] + move.target[0]) // 2,
                move.start[1],
            )
        else:
            self.curr_en_passant = ()
        self.en_passant_log.append(self.curr_en_passant)

        if move.castle:
            if move.target[1] - move.start[1] == 2:
                self.board[move.target[0], move.target[1] - 1] = self.board[
                    move.target[0], move.target[1] + 1
                ]
                self.board[move.target[0], move.target[1] + 1] = "--"
            else:
                self.board[move.target[0], move.target[1] + 1] = self.board[
                    move.target[0], move.target[1] - 2
                ]
                self.board[move.target[0], move.target[1] - 2] = "--"
        self.update_castle(move)
        self.castle_log.append(deepcopy(self.curr_castle))

        if notation:
            print(move.get_notation())

    def undo_move(self, notation: Optional[bool] = True) -> None:
        """
        This method undos the changes done by the last log
        and updates the game state by the previous log.
        -----
        Param
            `notation` : a flag whether to print out the move notation
        Return
            None
        """
        if len(self.move_log) != 0:
            prev_move = self.move_log.pop()

            self.board[prev_move.start[0],
                       prev_move.start[1]] = prev_move.piece_moved
            self.board[
                prev_move.target[0], prev_move.target[1]
            ] = prev_move.piece_captured

            self.en_passant_log.pop()
            self.curr_en_passant = self.en_passant_log[-1]
            if prev_move.en_passant:
                self.board[prev_move.target[0], prev_move.target[1]] = "--"
                self.board[
                    prev_move.start[0], prev_move.target[1]
                ] = prev_move.piece_captured

            self.castle_log.pop()
            self.curr_castle = self.castle_log[-1]
            if prev_move.castle:
                if prev_move.target[1] - prev_move.start[1] == 2:
                    self.board[
                        prev_move.target[0], prev_move.target[1] + 1
                    ] = self.board[prev_move.target[0], prev_move.target[1] - 1]
                    self.board[prev_move.target[0],
                               prev_move.target[1] - 1] = "--"
                else:
                    self.board[
                        prev_move.target[0], prev_move.target[1] - 2
                    ] = self.board[prev_move.target[0], prev_move.target[1] + 1]
                    self.board[prev_move.target[0],
                               prev_move.target[1] + 1] = "--"

            if prev_move.piece_moved == "wK":
                self.wk_pos = (prev_move.start[0], prev_move.start[1])
            if prev_move.piece_moved == "bK":
                self.bk_pos = (prev_move.start[0], prev_move.start[1])

            self.white_turn = not self.white_turn
            self.checkmate = False
            self.stalemate = False

            if notation:
                print(f"undo: {prev_move.get_notation()}")
