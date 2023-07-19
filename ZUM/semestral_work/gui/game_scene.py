"""
This module handles game gui.
"""

from typing import Optional
import copy as cp
import pygame as pg
from src.game_ai import GameAI
from src.game_engine import GameEngine
from src.game_state import GameState
from . import gui_constants as gc


class GameScene:
    """
    This class is used to display the current game state.
    It stores and display piece images and the chess board.
    It handles the user interaction.
    """

    piece_images = {}

    def __init__(self, game_state: GameState, game_engine: GameEngine, game_ai: GameAI) -> None:
        """
        This method initializes game screen.
        Load and the chess piece images.
        Set up the screen size and load the screen icon.
        Generate all legal moves for the first time.
        Receive game state, engine and ai.
        Set up human/ai player turn.
        -----
        Param
            `game_state` : the current game state
            `game_engine` : the current game engine
            `game_ai` : game ai engine
        Return
            None
        """
        # initialize pygame modules
        pg.init()

        self.load_image_pieces()
        self.screen = pg.display.set_mode((800, 800))
        pg.display.set_caption("My Chess Game 1.0")
        icon = pg.image.load("./gui/chess_images/icon.png")
        pg.display.set_icon(icon)
        self.clock = pg.time.Clock()
        self.game_state, self.init_state = game_state, cp.deepcopy(game_state)
        self.game_engine, self.init_engine = game_engine, cp.deepcopy(game_engine)
        self.game_ai = game_ai

        # True if is human on turn else False
        # the first is for white, the second for black
        self.human_player = [True,True]

    def display_screen(self) -> None:
        """
        This method is used to handle game screen.
        Draw chess pieces and the chess board.
        Receive player input.
        ------
        Return
            None
        """
        running = True
        move_made = False
        sq_selected = ()
        pl_click = []
        game_over = False
        # if start True, the player can choose game mode
        start = True

        while running:
            game_over = self.game_state.checkmate or self.game_state.stalemate
            human_white_player = (self.game_state.white_turn and self.human_player[0])
            human_black_player = (not self.game_state.white_turn and self.human_player[1])
            human_turn = human_white_player or human_black_player
            user_turn = human_turn and not start and not game_over

            # human player
            for event in pg.event.get():
                # close the app
                if event.type == pg.QUIT:
                    running = False
                # mouse click
                if event.type == pg.MOUSEBUTTONDOWN and user_turn:
                    sq_selected, pl_click, move_made = self.user_player(sq_selected, pl_click)
                # key click
                if event.type == pg.KEYDOWN:
                    # multiplayer mode selected
                    if event.key == pg.K_s and start:
                        start = False
                        self.human_player = [False, False]
                    # human player plays for white pieces
                    if event.key == pg.K_b and start:
                        start = False
                        self.human_player = [False, True]
                    # human player plays for black pieces
                    if event.key == pg.K_w and start:
                        start = False
                        self.human_player = [True, False]
                    # undo button
                    if event.key == pg.K_z and not start:
                        self.game_state.undo_move()
                        move_made = True
                        game_over = False
                    # restart button
                    if event.key == pg.K_r and not start:
                        for _ in range(len(self.game_state.move_log)):
                            self.game_state.undo_move(False)
                            move_made = True
                            game_over = False
                        sq_selected = ()
                        pl_click = []
                        self.human_player = [True, True] # hot fix
                        start = True
            # AI player
            if not game_over and not human_turn and not start:
                move_made = self.ai_player(game_over=game_over)

            # if move made then generate new possible moves
            if not game_over and move_made and not start:
                self.game_engine.generate_moves()
                move_made = False

            self.draw_game_state(sq_selected)
            self.game_ending()
            # my very simple menu :-(
            if start:
                self.draw_text("Press 's', 'w' or 'b' to play", "black")

            self.clock.tick(gc.MAX_FPS)
            pg.display.flip()

    def game_ending(self) -> None:
        """
        This method is used to display the game ending.
        Either draw or checkmated.
        ------
        Return
            None
        """
        if self.game_state.checkmate:
            if self.game_state.white_turn:
                self.draw_text("Black win by checkmate")
            else:
                self.draw_text("White win by checkmate")
        elif self.game_state.stalemate:
            self.draw_text("Draw")

    def user_player(self, sq_selected: tuple, pl_click: list) -> tuple:
        """
        This method is used to handle user moves.

        -----
        Param
            `sq_selected` : position of selected square
            `pl_click` : list of player clicks
        Return
            selected square, player click and move made
        """
        position = pg.mouse.get_pos()
        col = position[0] // gc.SQUARE_LENGTH
        row = position[1] // gc.SQUARE_LENGTH
        # unselect a square if selected before
        if sq_selected == (row, col):
            sq_selected = ()
            pl_click = []
        else:
            sq_selected = (row, col)
            pl_click.append(sq_selected)

        was_legal_move = False
        if len(pl_click) == 2:
            was_legal_move = self.game_engine.move(pl_click[0], pl_click[1])
            if was_legal_move:
                sq_selected = ()
                pl_click = []
            # if the second click is on a friend piece the
            # player can choose the target position again
            else:
                pl_click = [sq_selected]
        return sq_selected, pl_click, was_legal_move

    def ai_player(self, game_over: bool) -> bool:
        """
        This method is used to generate AI moves.
        In some strange cases the min max algorithm does not
        return any moves, in that case a random move is played.
        ------
        Param
            `game_over` : a flag if the game ended
        Return
            True if move made else False
        """
        ai_move = self.game_ai.call_min_max_moves(
            self.game_state, self.game_engine)
        if ai_move is None and not game_over:
            self.game_engine.generate_moves()
            ai_move = self.game_ai.random_moves(
                self.game_engine.valid_moves)
        if not game_over:
            self.game_state.update_position(ai_move)
            return True
        return False

    def draw_text(self,
                  text: str,
                  color: Optional[str] = "red",
                  font_size: Optional[int] = 48) -> None:
        """
        This method draw text on game sreen.

        -----
        Param
            `text` : screen text
            `color` : text colour
            `font_size` : text size
        Return
            None
        """
        font = pg.font.SysFont("Helvetica", font_size, True, False)
        text_object = font.render(text, 0, pg.Color(color))

        vertical_shift = gc.SCREEN_LENGTH/2 - text_object.get_width()/2
        horizontal_shift = gc.SCREEN_LENGTH/2 - text_object.get_height()/2
        text_loc = pg.Rect(0, 0, gc.SCREEN_LENGTH, gc.SCREEN_LENGTH).move(
            vertical_shift, horizontal_shift)

        self.screen.blit(text_object, text_loc)

    def load_image_pieces(self) -> None:
        """
        This method loads piece images.
        Pictures taken from https://drive.google.com/drive/folders/1qH7IQj5lj7o3MQIb5TAZhsDr_5f9p8aq
        ------
        Return
            None
        """
        chess_pieces = ["bR", "bN", "bB", "bQ", "bK",
                        "bP", "wR", "wN", "wB", "wQ", "wK", "wP"]

        for piece in chess_pieces:
            self.piece_images[piece] = pg.image.load(
                f"./gui/chess_images/{piece}.png")

    def draw_game_state(self, sq_selected: tuple) -> None:
        """
        This method is used to draw the current game state.

        ------
        Return
            None
        """
        self.draw_board()
        self.highlight_squares(sq_selected)
        self.draw_pieces()

    def highlight_squares(self, sq_selected: tuple) -> None:
        """
        This method is used to hightlight the selected square.
        Highlight the possible squares where the piece can move
        ------
        Return
            None
        """
        if sq_selected != ():
            rank, file = sq_selected
            square_selected_piece = self.game_state.board[sq_selected]
            if square_selected_piece[0] == ("w" if self.game_state.white_turn else "b"):
                surface = pg.Surface((gc.SQUARE_LENGTH, gc.SQUARE_LENGTH))
                surface.set_alpha(150)

                surface.fill(pg.Color("red"))
                self.screen.blit(
                    surface, (file*gc.SQUARE_LENGTH, rank*gc.SQUARE_LENGTH))

                surface.fill(pg.Color("yellow"))
                for move in self.game_engine.valid_moves:
                    mv_rank, mv_file = move.target
                    if sq_selected == move.start:
                        self.screen.blit(
                            surface, (mv_file*gc.SQUARE_LENGTH, mv_rank*gc.SQUARE_LENGTH))

    def draw_board(self) -> None:
        """
        This method is used to display the chess board.
        Taken from https://www.chess.com/terms/chessboard
        ------
        Return
            None
        """
        chess_board = pg.image.load("./gui/chess_images/chess_board.png")
        self.screen.blit(chess_board, (0, 0))

    def draw_pieces(self) -> None:
        """
        This method display each individual piece on screen.

        ------
        Return
            None
        """
        for row in range(gc.BOARD_DIMENSION):
            for col in range(gc.BOARD_DIMENSION):
                piece = self.game_state.board[row][col]
                if piece != "--":
                    columns, rows = col*gc.SQUARE_LENGTH, row*gc.SQUARE_LENGTH
                    width = height = gc.SQUARE_LENGTH
                    self.screen.blit(self.piece_images[piece], pg.Rect(
                        columns, rows, width, height))
