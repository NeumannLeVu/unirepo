"""
This module handles game engine.
"""

from typing import Optional
from copy import deepcopy
import numpy as np
from .game_state import GameState, Move


class GameEngine:
    """
    This class is used to store all legal moves.
    It generates all possible moves and removes those
    that makes the player's king is in check.
    It also handles castling moves.
    """
    valid_moves = np.array([])

    def __init__(self, g_state: GameState) -> None:
        """
        This method initializes pseudo moves.
        It generates all legal moves for the first time.
        It passes the current game state.
        -----
        Param
            `g_state` : current game state
        Return
            None
        """
        self.g_state = g_state
        self.pseudo_moves = PiecePseudoMoves()
        self.all_legal_moves()

    def game_over(self) -> None:
        """
        This method prints out the final game result.

        ------
        Return
            None
        """
        if self.g_state.white_turn and self.g_state.checkmate:
            print("w 0-1 b")
        if not self.g_state.white_turn and self.g_state.checkmate:
            print("w 1-0 b")
        if self.g_state.stalemate:
            print("w 0.5-0.5 b")

    def generate_moves(self) -> None:
        """
        This method clears the array of valid moves and
        then generates and stores the new moves.
        It the game ended it prints the game result.
        ------
        Return
            None
        """
        self.valid_moves = np.array([])
        self.all_legal_moves()
        self.game_over()

    def move(self, start: tuple, target: tuple) -> bool:
        """
        This method checks if the given moves was legal.

        -----
        Param
            `start` : the piece starting position
            `target` : the piece target position
        Return
            None
        """
        move = Move(start, target, self.g_state.board)

        for valid_move in self.valid_moves:
            if move == valid_move:
                self.g_state.update_position(valid_move)
                return True
        return False

    def draw_by_material(self):
        """
        This method checks if the game resulted in draw
        given only two pieces left (both kings).
        -----
        Param
            `g_state` : current game state
        Return
            the number of pieces that are left on the board
        """
        cnt = 0
        for rank in range(self.g_state.board.shape[0]):
            for file in range(self.g_state.board.shape[1]):
                if self.g_state.board[rank, file] == "--":
                    continue
                cnt += 1
        return cnt == 2

    def all_legal_moves(self) -> np.array:
        """
        This method generate and checks all legal
        moves that can be made by a player.
        Stores all moves to the class array.

        Naive algorithm is used, as for each player's possible
        moves every enemy move is generated to check if the player
        move is under attack. A better implementation would be to
        check the king's current position and his possible moves and
        check if the king is under attack and check the pin pieces.
        ------
        Return
            the array of possible valid moves
        """
        if self.draw_by_material():
            self.g_state.stalemate = True
            return []

        white_turn = self.g_state.white_turn
        # make a copy of castle log as classes are mutable
        castle_log = deepcopy(self.g_state.castle_log)
        curr_castle = deepcopy(self.g_state.curr_castle)
        king_position = self.g_state.wk_pos if white_turn else self.g_state.bk_pos

        # generate all pseudo legal moves
        generate_moves = np.array(
            self.pseudo_moves.all_pseudo_legal_moves(white_turn, self.g_state))
        # generate all possible castle moves if there is
        w_castle_rights = (curr_castle.wks or curr_castle.wqs)
        b_castle_rights = (curr_castle.bks or curr_castle.bqs)
        if (white_turn and w_castle_rights) or (not white_turn and b_castle_rights):
            castle_moves = np.array(
                self.get_castle_moves(king_position, white_turn))
            if None not in castle_moves:
                generate_moves = np.concatenate(
                    [generate_moves, castle_moves], axis=None)

        # make every moves then generate the enemy's moves
        # and check if their piece attacks the player's king
        for move in generate_moves:
            self.g_state.update_position(move, notation=False)
            pawn_promotion = move.pawn_promotion
            if self.in_check(white_turn):
                index = np.argwhere(generate_moves == move)
                generate_moves = np.delete(generate_moves, index)
            self.g_state.undo_move(False)
            move.pawn_promotion = pawn_promotion

        self.g_state.curr_castle = curr_castle
        self.g_state.castle_log = castle_log

        # store all valid moves in an array
        self.valid_moves = generate_moves

        # if the array is empty, the game has ended
        if self.valid_moves.size == 0:
            # if the current player cannot move
            # check if his king is being attacked
            self.g_state.white_turn = not white_turn
            if self.in_check(white_turn):
                self.g_state.checkmate = True
            else:
                self.g_state.stalemate = True
            self.g_state.white_turn = white_turn
        return self.valid_moves

    def in_check(self, white_turn: bool) -> bool:
        """
        This method checks if the current player is in check.
        -----
        Param
            `white_turn` : current player turn
        Return
            if the player's king is under attack
        """
        king_location = self.g_state.wk_pos if white_turn else self.g_state.bk_pos
        return self.under_attack(king_location)

    def under_attack(self, position: tuple, opponent_colour: Optional[bool] = False) -> bool:
        """
        This method checks if the given position
        is under attack.
        -----
        Param
            `position` : the position to check
            `opponent_colour` : a flag to check
                the player's or his enemy's position
        Return
            if the position is under attack
        """
        colour_to_check = (
            not self.g_state.white_turn) if opponent_colour else self.g_state.white_turn
        enemy_moves = np.array(
            self.pseudo_moves.all_pseudo_legal_moves(colour_to_check, self.g_state))

        for move in enemy_moves:
            if move.target == position:
                return True
        return False

    def get_castle_moves(self, position: tuple, white_turn: bool) -> list:
        """
        This method generates possible castle moves.

        -----
        Param
            `position` : position to check
            `opponent_colour` : a flag to check
            the player's or his enemy's position
        Return
            list of possible moves
        """
        castle_moves = []

        # cannot castle if the king is under attack
        if self.under_attack(position):
            return castle_moves

        curr_castle = self.g_state.curr_castle
        white_castle = (curr_castle.wks, curr_castle.wqs)
        black_castle = (curr_castle.bks, curr_castle.bqs)
        king_cs, queen_cs = white_castle if white_turn else black_castle

        if king_cs:
            self.k_castle_moves(position, castle_moves, white_turn)
        if queen_cs:
            self.q_castle_moves(position, castle_moves, white_turn)
        return castle_moves

    def k_castle_moves(self, start: tuple, castle_moves: list, white_turn: bool) -> None:
        """
        This method checks possible king's side castle moves.
        If no square on the king's move is under attack or taken
        by other pieces, then generate and store the move.
        -----
        Param
            `start` : castling moves on the given position
            `castle_moves` : list of possible castle moves
        Return
            None
        """
        next_one_move = (start[0], start[1]+1)
        next_two_moves = (start[0], start[1]+2)
        piece_one_mv_next = self.g_state.board[next_one_move]
        piece_two_mv_next = self.g_state.board[next_two_moves]

        if piece_one_mv_next == "--" and piece_two_mv_next == "--" and not self.in_check(white_turn):
            one_next_attacked = self.under_attack(next_one_move, opponent_colour=True)
            two_next_attacked = self.under_attack(next_two_moves, opponent_colour=True)
            if not one_next_attacked and not two_next_attacked:
                castle_moves.append(
                    Move(start, next_two_moves, self.g_state.board, castle=True))

    def q_castle_moves(self, start: tuple, castle_moves: list, white_turn: bool) -> None:
        """
        This method checks possible queen's side castle moves.
        If no square on the king's move is under attack or taken
        by other pieces, then generate and store the move.
        -----
        Param
            `start` : castling moves on the given position
            `castle_moves` : list of possible castle moves
        Return
            None
        """
        next_one_move = (start[0], start[1]-1)
        next_two_moves = (start[0], start[1]-2)
        next_three_moves = (start[0], start[1]-3)
        piece_one_mv_next = self.g_state.board[next_one_move]
        piece_two_mv_next = self.g_state.board[next_two_moves]
        piece_three_mv_next = self.g_state.board[next_three_moves]

        if piece_one_mv_next == "--" and piece_two_mv_next == "--" and piece_three_mv_next == "--" and not self.in_check(white_turn):
            one_next_attacked = self.under_attack(next_one_move, opponent_colour=True)
            two_next_attacked = self.under_attack(next_two_moves, opponent_colour=True)
            if not one_next_attacked and not two_next_attacked:
                castle_moves.append(
                    Move(start, next_two_moves, self.g_state.board, castle=True, k_s=False))


class PiecePseudoMoves:
    """
    This class is used to generate all
    pseudo legal moves for each chess piece.
    """

    # stores each piece move method
    piece_moves = {}

    def __init__(self):
        """
        This method is used to initialize
        a method dictionary.
        ------
        Return
            None
        """
        self.piece_moves["P"] = self.pawn_moves
        self.piece_moves["R"] = self.rook_moves
        self.piece_moves["N"] = self.knight_moves
        self.piece_moves["B"] = self.bishop_moves
        self.piece_moves["Q"] = self.queen_moves
        self.piece_moves["K"] = self.king_moves
        self.curr_state = None

    def all_pseudo_legal_moves(self, white_turn: bool, g_state: GameState) -> list:
        """
        This method is used to generate all posibble
        piece moves without checking if the king is
        under attack (pseudo legal moves).
        -----
        Param
            `white_turn` : the current player
            `g_state` : the current game state
        Return
            list of all pseudo moves
        """
        gen_moves = []
        self.curr_state = g_state
        for row in range(len(self.curr_state.board)):
            for col in range(len(self.curr_state.board)):
                piece = self.curr_state.board[row, col]
                if piece[0] == "w" and white_turn or piece[0] == "b" and not white_turn:
                    self.piece_moves[piece[1]](row, col, white_turn, gen_moves)
        return gen_moves

    def piece_in_place(self, rank: int, file: int) -> bool:
        """
        This method is used to check
        if the piece is within the board.
        -----
        Param
            `rank` : the current rank position
            `file` : the current file position
        Return
            True if position is within the board else False
        """
        return 0 <= rank < 8 and 0 <= file < 8

    def pawn_direction_forward(self, start: tuple, target: tuple, gen_moves: list) -> None:
        """
        This method generates pawn
        move forward on an open field.
        -----
        Param
            `start` : the starting position
            `target` : the target position
            `gen_moves` : list of generated moves
        Return
            None
        """
        next_move = self.curr_state.board[target]
        if next_move == "--":
            gen_moves.append(Move(start, target, self.curr_state.board))

    def pawn_capture(self, start: tuple, target: tuple, enemy: bool, gen_moves: list) -> None:
        """
        This method generates pawn move
        with capturing an enemy piece.
        -----
        Param
            `start` : the starting position
            `target` : the target position
            `enemy` : enemy player colour
            `gen_moves` : list of generated moves
        Return
            None
        """
        if self.piece_in_place(*target):
            if self.curr_state.board[target][0] == enemy:
                gen_moves.append(Move(start, target, self.curr_state.board))
            # en passant capture
            elif target == self.curr_state.curr_en_passant:
                gen_moves.append(
                    Move(start, target, self.curr_state.board, en_passant=True))

    def pawn_moves(self, rank: int, file: int, white_turn: bool, gen_moves: list) -> None:
        """
        This method generates general pawn moves.
        A piece can move forward by one square,
        or by two squares in the begining on the
        open field. It can capture an enemy piece
        one square diagonal or by en passant move.
        -----
        Param
            `start` : the starting position
            `target` : the target position
            `white_turn` : the current player
            `gen_moves` : list of generated moves
        Return
            None
        """
        start = (rank, file)
        enemy = "b" if white_turn else "w"
        next_rank = rank-1 if white_turn else rank+1

        self.pawn_direction_forward(start, (next_rank, start[1]), gen_moves)
        for next_file in [file-1, file+1]:
            self.pawn_capture(start, (next_rank, next_file), enemy, gen_moves)

        # pawns can move two squares forward in the begining
        if white_turn and rank == 6 and self.curr_state.board[rank-1, start[1]] == "--":
            self.pawn_direction_forward(start, (rank-2, start[1]), gen_moves)
        elif not white_turn and rank == 1 and self.curr_state.board[rank+1, start[1]] == "--":
            self.pawn_direction_forward(start, (rank+2, start[1]), gen_moves)

    def rook_moves(self, rank: int, file: int, white_turn: bool, gen_moves: list) -> None:
        """
        This method generates general rook moves.
        A piece can move in any direction horizonatally
        or vertically on an open field or capture an enemy
        piece. By moving it a player looses the castle right
        on the respective rook side.
        -----
        Param
            `start` : the starting position
            `target` : the target position
            `white_turn` : the current player
            `gen_moves` : list of generated moves
        Return
            None
        """
        start = (rank, file)
        friend, enemy = ("w", "b") if white_turn else ("b", "w")
        for axis, move in [(0, rank), (1, file)]:
            for direction in [(move+1, self.curr_state.board.shape[0]), (move-1, -1, -1)]:
                for pos in range(*direction):
                    target = (pos, start[1]) if axis == 0 else (start[0], pos)
                    next_move = self.curr_state.board[target][0]
                    if next_move == friend:
                        break
                    gen_moves.append(
                        Move(start, target, self.curr_state.board))
                    if next_move == enemy:
                        break

    def knight_moves(self, rank: int, file: int, white_turn: bool, gen_moves: list) -> None:
        """
        This method generates general knight moves.
        A piece can moves two squares vertically and
        one square horizontally, or two squares horizontally
        and one square vertically. It can only land on an
        open field or capture an enemy piece.
        -----
        Param
            `start` : the starting position
            `target` : the target position
            `white_turn` : the current player
            `gen_moves` : list of generated moves
        Return
            None
        """
        start = (rank, file)
        for direction in [([-2, 2], [-1, 1]), ([-1, 1], [-2, 2])]:
            for rank_inc in direction[0]:
                for file_inc in direction[1]:
                    target = (start[0]+rank_inc, start[1]+file_inc)
                    if self.piece_in_place(*target):
                        next_move = self.curr_state.board[target]
                        if white_turn and next_move[0] != "w":
                            gen_moves.append(
                                Move(start, target, self.curr_state.board))
                        elif not white_turn and next_move[0] != "b":
                            gen_moves.append(
                                Move(start, target, self.curr_state.board))

    def bishop_moves(self, rank: int, file: int, white_turn: bool, gen_moves: list) -> None:
        """
        This method generates general bishop moves.
        A piece can moves in any direction diagonally
        on an open field or capture of an enemy piece.
        -----
        Param
            `start` : the starting position
            `target` : the target position
            `white_turn` : the current player
            `gen_moves` : list of generated moves
        Return
            None
        """
        start = (rank, file)
        friend, enemy = ("w", "b") if white_turn else ("b", "w")
        for inc in [-1, 1]:
            for iterate in [(rank+1, self.curr_state.board.shape[0]), (rank-1, -1, -1)]:
                file_next = start[1]
                for rank_next in range(*iterate):
                    file_next += inc
                    target = (rank_next, file_next)
                    if not self.piece_in_place(*target):
                        break
                    next_move = self.curr_state.board[target]
                    if next_move[0] == friend:
                        break
                    gen_moves.append(
                        Move(start, target, self.curr_state.board))
                    if next_move[0] == enemy:
                        break

    def queen_moves(self, rank: int, file: int, white_turn: bool, gen_moves: list) -> None:
        """
        This method generates general queen moves.
        A piece can move just like rook or bishop.
        -----
        Param
            `start` : the starting position
            `target` : the target position
            `white_turn` : the current player
            `gen_moves` : list of generated moves
        Return
            None
        """
        self.rook_moves(rank, file, white_turn, gen_moves)
        self.bishop_moves(rank, file, white_turn, gen_moves)

    def king_moves(self, rank: int, file: int, white_turn: bool, gen_moves: list) -> None:
        """
        This method generates general king moves.
        A piece can move in any direction by one square.
        It cannot be captured. By moving a king it also
        looses the castle right.
        -----
        Param
            `start` : the starting position
            `target` : the target position
            `white_turn` : the current player
            `gen_moves` : list of generated moves
        Return
            None
        """
        start = (rank, file)
        for rank_inc in [-1, 0, 1]:
            for file_inc in [-1, 0, 1]:
                target = (rank+rank_inc, file+file_inc)
                if (rank_inc != 0 or file_inc != 0) and self.piece_in_place(*target):
                    next_move = self.curr_state.board[target]
                    if white_turn and next_move[0] != "w":
                        gen_moves.append(
                            Move(start, target, self.curr_state.board))
                    elif not white_turn and next_move[0] != "b":
                        gen_moves.append(
                            Move(start, target, self.curr_state.board))
