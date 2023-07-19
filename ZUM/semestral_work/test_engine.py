"""
Testing file
"""

import pytest as pt
from src.game_state import GameState, Move
from src.game_engine import GameEngine

# piece move tests
piece_moves_board = [["bR", "bN", "bB", "--", "bK", "--", "bN", "bR"],
                     ["bP", "bP", "bP", "bP", "bP", "bP", "--", "--"],
                     ["--", "--", "--", "--", "--", "--", "--", "--"],
                     ["--", "--", "wB", "--", "--", "wN", "--", "--"],
                     ["--", "--", "bP", "wR", "bB", "bQ", "bP", "--"],
                     ["wN", "--", "--", "--", "wP", "--", "--", "--"],
                     ["wP", "wP", "wP", "wP", "--", "--", "wP", "wP"],
                     ["wR", "--", "wB", "wQ", "wK", "--", "--", "--"]]


@pt.fixture
def piece_moves_gs():
    """
    fixture
    """
    return GameState(piece_moves_board)


@pt.fixture
def piece_moves_ge(piece_moves_gs):
    """
    fixture
    """
    return GameEngine(piece_moves_gs)


def test_pawn_moves(piece_moves_gs, piece_moves_ge):
    """test"""
    old_game_board = piece_moves_gs.board
    # moving forward, but block by a friend piece
    start, end = (6, 0), (5, 0)
    assert piece_moves_ge.move(start, end) is False
    end = (4, 0)
    assert piece_moves_ge.move(start, end) is False

    # moving forward, but not block by a friend piece
    start, end = (6, 1), (5, 1)
    assert piece_moves_ge.move(start, end) is True
    # test undo
    piece_moves_gs.undo_move()
    assert (old_game_board == piece_moves_gs.board).all()
    end = (4, 1)
    assert piece_moves_ge.move(start, end) is True

    piece_moves_gs.undo_move()
    # capture an enemy piece
    start, end = (6, 2), (4, 2)
    assert piece_moves_ge.move(start, end) is False
    start, end = (5, 4), (4, 5)
    move = Move(start, end, piece_moves_gs.board)

    assert move in piece_moves_ge.valid_moves
    assert move.piece_captured == "bQ"

    # capture a friend piece
    end = (4, 3)
    assert piece_moves_ge.move(start, end) is False


def test_rook_moves(piece_moves_gs, piece_moves_ge):
    """test"""
    # nonsense move
    start, end = (4, 3), (5, 0)
    assert piece_moves_ge.move(start, end) is False

    # capture an enemy piece
    end = (4, 4)
    move = Move(start, end, piece_moves_gs.board)
    assert move in piece_moves_ge.valid_moves
    assert move.piece_captured == "bB"
    end = (4, 5)
    assert piece_moves_ge.move(start, end) is False


def test_knight_moves(piece_moves_gs, piece_moves_ge):
    """test"""
    # nonsense move
    start, end = (3, 5), (5, 0)
    assert piece_moves_ge.move(start, end) is False

    # capture an enemy piece
    end = (1, 4)
    move = Move(start, end, piece_moves_gs.board)
    assert move in piece_moves_ge.valid_moves
    assert move.piece_captured == "bP"

    # capture a friend piece
    end = (6, 5)
    assert piece_moves_ge.move(start, end) is False


def test_bishop_moves(piece_moves_gs, piece_moves_ge):
    """test"""
    # nonsense move
    start, end = (3, 2), (5, 0)
    assert piece_moves_ge.move(start, end) is False

    # capture a friend piece
    end = (4, 3)
    assert piece_moves_ge.move(start, end) is False

    # capture an enemy piece
    end = (1, 4)
    move = Move(start, end, piece_moves_gs.board)
    assert move in piece_moves_ge.valid_moves
    assert move.piece_captured == "bP"


def test_queen_moves(piece_moves_gs, piece_moves_ge):
    """test"""
    start, end = (7, 3), (5, 0)
    assert piece_moves_ge.move(start, end) is False

    # capture an enemy piece
    end = (4, 6)
    move = Move(start, end, piece_moves_gs.board)
    assert move in piece_moves_ge.valid_moves
    assert move.piece_captured == "bP"

    # capture a friend piece
    end = (6, 2)
    assert piece_moves_ge.move(start, end) is False

    # move over a piece
    end = (5, 1)
    assert piece_moves_ge.move(start, end) is False


def test_king_moves(piece_moves_ge):
    """test"""
    # nonsense move
    start, end = (7, 4), (5, 0)
    assert piece_moves_ge.move(start, end) is False

    # capture a friend piece
    end = (7, 3)
    assert piece_moves_ge.move(start, end) is False

    # move to a square under attack
    end = (7, 5)
    assert piece_moves_ge.move(start, end) is False


# en passant moves
en_passant_board = [["bR", "bN", "bB", "--", "bK", "bB", "bN", "bR"],
                    ["bP", "bP", "bP", "bQ", "bP", "bP", "bP", "bP"],
                    ["--", "--", "--", "--", "--", "--", "--", "--"],
                    ["wK", "--", "--", "--", "--", "--", "--", "--"],
                    ["--", "wP", "--", "--", "--", "--", "--", "--"],
                    ["--", "--", "--", "--", "--", "--", "--", "--"],
                    ["wP", "--", "wP", "wP", "wP", "wP", "wP", "wP"],
                    ["wR", "wN", "wB", "wQ", "--", "wB", "wN", "wR"]]


@pt.fixture
def en_passant_gs():
    """
    fixture
    """
    return GameState(en_passant_board)


@pt.fixture
def en_passant_ge(en_passant_gs):
    """
    fixture
    """
    return GameEngine(en_passant_gs)


def test_en_passant(en_passant_gs, en_passant_ge):
    """test"""
    # white pawn push to the 3rd rank
    start, end = (4, 1), (3, 1)
    assert en_passant_ge.move(start, end) is True

    # black pawn first move to 3rd rank
    en_passant_ge.generate_moves()
    start, end = (1, 2), (3, 2)
    assert en_passant_ge.move(start, end) is True

    # white capture black pawn by en passant
    en_passant_ge.generate_moves()
    start, end = (3, 1), (2, 2)
    assert en_passant_ge.move(start, end) is True

    # undo move
    en_passant_gs.undo_move()

    # push other piece and loose en passant
    en_passant_ge.generate_moves()
    start, end = (6, 7), (5, 7)
    assert en_passant_ge.move(start, end) is True

    en_passant_ge.generate_moves()
    start, end = (1, 7), (2, 7)
    assert en_passant_ge.move(start, end) is True

    # white capture cannot black pawn by en passant
    en_passant_ge.generate_moves()
    start, end = (3, 1), (2, 2)
    assert en_passant_ge.move(start, end) is False


def test_en_passant_blocked_by_check(en_passant_ge):
    """test"""
    # white pawn push to the 3rd rank
    start, end = (4, 1), (3, 1)
    assert en_passant_ge.move(start, end) is True

    # black queen pin the white pawn
    en_passant_ge.generate_moves()
    start, end = (1, 3), (3, 3)
    assert en_passant_ge.move(start, end) is True

    en_passant_ge.generate_moves()
    start, end = (6, 7), (5, 7)
    assert en_passant_ge.move(start, end) is True

    # black pawn first move to 3rd rank
    en_passant_ge.generate_moves()
    start, end = (1, 2), (3, 2)
    assert en_passant_ge.move(start, end) is True

    # white capture black pawn by en passant
    en_passant_ge.generate_moves()
    start, end = (3, 1), (2, 2)
    assert en_passant_ge.move(start, end) is False


# castle
castle_board = [["bR", "bN", "bB", "bQ", "bK", "bB", "bN", "bR"],
                ["bP", "bP", "bP", "bP", "bP", "bP", "bP", "bP"],
                ["--", "--", "--", "--", "--", "--", "--", "--"],
                ["--", "bQ", "--", "--", "--", "--", "--", "--"],
                ["--", "--", "--", "--", "--", "--", "--", "--"],
                ["--", "--", "--", "--", "--", "--", "--", "--"],
                ["wP", "wP", "--", "wP", "wP", "--", "--", "wP"],
                ["wR", "wN", "--", "--", "wK", "wB", "--", "wR"]]


@pt.fixture
def castle_gs():
    """
    fixture
    """
    return GameState(castle_board)


@pt.fixture
def castle_ge(castle_gs):
    """
    fixture
    """
    return GameEngine(castle_gs)


def test_castle(castle_gs, castle_ge):
    """test"""
    # cannot castle to king side because of a friendly piece
    start, end = (7, 4), (7, 6)
    assert castle_ge.move(start, end) is False
    assert castle_gs.curr_castle.wks is True
    assert castle_gs.curr_castle.wqs is True
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True

    start, end = (7, 4), (7, 2)
    assert castle_ge.move(start, end) is False
    assert castle_gs.curr_castle.wks is True
    assert castle_gs.curr_castle.wqs is True
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True

    # move a friend piece out
    start, end = (7, 5), (5, 7)
    assert castle_ge.move(start, end) is True
    assert castle_gs.curr_castle.wks is True
    assert castle_gs.curr_castle.wqs is True
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True
    castle_ge.generate_moves()

    start, end = (1, 7), (2, 7)
    assert castle_ge.move(start, end) is True
    assert castle_gs.curr_castle.wks is True
    assert castle_gs.curr_castle.wqs is True
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True
    castle_ge.generate_moves()

    # king side castle
    start, end = (7, 4), (7, 6)
    assert castle_ge.move(start, end) is True
    assert castle_gs.curr_castle.wks is False
    assert castle_gs.curr_castle.wqs is False
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True
    assert castle_gs.board[end] == "wK"
    assert castle_gs.board[7, 5] == "wR"
    castle_ge.generate_moves()

    castle_gs.undo_move()
    castle_ge.generate_moves()

    # move a friend piece away
    start, end = (7, 1), (5, 0)
    assert castle_ge.move(start, end) is True
    assert castle_gs.curr_castle.wks is True
    assert castle_gs.curr_castle.wqs is True
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True
    castle_ge.generate_moves()

    # enemy queen block the queen side castle
    start, end = (3, 1), (3, 2)
    assert castle_ge.move(start, end) is True
    assert castle_gs.curr_castle.wks is True
    assert castle_gs.curr_castle.wqs is True
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True
    castle_ge.generate_moves()

    start, end = (7, 4), (7, 2)
    assert castle_ge.move(start, end) is False
    assert castle_gs.curr_castle.wks is True
    assert castle_gs.curr_castle.wqs is True
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True

    # block the enemy queen from attacking the queen side castle
    start, end = (5, 0), (6, 2)
    assert castle_ge.move(start, end) is True
    assert castle_gs.curr_castle.wks is True
    assert castle_gs.curr_castle.wqs is True
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True
    castle_ge.generate_moves()

    start, end = (3, 2), (2, 2)
    assert castle_ge.move(start, end) is True
    assert castle_gs.curr_castle.wks is True
    assert castle_gs.curr_castle.wqs is True
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True
    castle_ge.generate_moves()

    # cannot make queen side castle due to rook making first move
    start, end = (7, 0), (7, 1)
    assert castle_ge.move(start, end) is True
    assert castle_gs.curr_castle.wks is True
    assert castle_gs.curr_castle.wqs is False
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True

    castle_gs.undo_move()

    # make queen side castle
    start, end = (7, 4), (7, 2)
    assert castle_ge.move(start, end) is True
    assert castle_gs.curr_castle.wks is False
    assert castle_gs.curr_castle.wqs is False
    assert castle_gs.curr_castle.bks is True
    assert castle_gs.curr_castle.bqs is True


# chessmate or stalemate
endgame_board = [["--", "--", "--", "bR", "bK", "bR", "--", "--"],
                 ["--", "bR", "--", "bQ", "--", "--", "--", "--"],
                 ["--", "--", "--", "--", "--", "--", "--", "--"],
                 ["--", "--", "--", "--", "--", "--", "--", "--"],
                 ["--", "--", "--", "--", "--", "--", "--", "--"],
                 ["bR", "--", "--", "--", "--", "--", "--", "--"],
                 ["--", "--", "--", "--", "--", "--", "--", "--"],
                 ["--", "--", "--", "--", "wK", "--", "--", "--"]]


@pt.fixture
def endgame_gs():
    """
    fixture
    """
    return GameState(endgame_board)


@pt.fixture
def endgame_ge(endgame_gs):
    """
    fixture
    """
    return GameEngine(endgame_gs)


def test_endgame(endgame_gs, endgame_ge):
    """test"""
    start, end = (7, 4), (6, 4)
    assert endgame_ge.move(start, end) is True
    endgame_ge.generate_moves()

    # check stalemate
    start, end = (1, 1), (7, 1)
    assert endgame_ge.move(start, end) is True
    endgame_ge.generate_moves()
    assert endgame_gs.stalemate is True

    endgame_gs.undo_move()
    endgame_ge.generate_moves()

    # check checkmate
    start, end = (1, 3), (7, 3)
    assert endgame_ge.move(start, end) is True
    endgame_ge.generate_moves()
    assert endgame_gs.checkmate is True
