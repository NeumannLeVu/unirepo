"""
main file
"""

from src import game_state as gs
from src import game_engine as ge
from src import game_ai as ai
from gui import game_scene as gc

# initial piece position on the board
init_board = [["bR", "bN", "bB", "bQ", "bK", "bB", "bN", "bR"],
              ["bP", "bP", "bP", "bP", "bP", "bP", "bP", "bP"],
              ["--", "--", "--", "--", "--", "--", "--", "--"],
              ["--", "--", "--", "--", "--", "--", "--", "--"],
              ["--", "--", "--", "--", "--", "--", "--", "--"],
              ["--", "--", "--", "--", "--", "--", "--", "--"],
              ["wP", "wP", "wP", "wP", "wP", "wP", "wP", "wP"],
              ["wR", "wN", "wB", "wQ", "wK", "wB", "wN", "wR"]]

# call main as script
if __name__ == "__main__":
    state = gs.GameState(init_board)
    engine = ge.GameEngine(state)
    game_ai = ai.GameAI()
    scene = gc.GameScene(state, engine, game_ai)
    scene.display_screen()
    