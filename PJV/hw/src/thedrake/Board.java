package thedrake;

public class Board {
    private final int dimension;
    private final BoardTile[][] board;
    // Konstruktor. Vytvoří čtvercovou hrací desku zadaného rozměru, kde všechny dlaždice jsou prázdné, tedy BoardTile.EMPTY
    public Board(int dimension) {
        // Místo pro váš kód
        this.dimension = dimension;
        board = new BoardTile[dimension][dimension];

        for (int i = 0; i < dimension; i++) {
            for (int j = 0; j < dimension; j++) {
                board[i][j] = BoardTile.EMPTY;
            }
        }
    }

    private Board(int dimension, BoardTile [][] board) {
        this.dimension = dimension;
        this.board = board;
    }

    // Rozměr hrací desky
    public int dimension() {
        // Místo pro váš kód
        return dimension;
    }

    // Vrací dlaždici na zvolené pozici.
    public BoardTile at(TilePos pos) {
        // Místo pro váš kód
        return board[pos.i()][pos.j()];
    }

    // Vytváří novou hrací desku s novými dlaždicemi. Všechny ostatní dlaždice zůstávají stejné
    public Board withTiles(TileAt... ats) {
        // Místo pro váš kód
        BoardTile[][] newBoard = new BoardTile[dimension][dimension];

        for (int i = 0; i < this.dimension; i++) {
            newBoard[i] = this.board[i].clone();
        }

        for (TileAt t : ats) {
            newBoard[t.pos.i()][t.pos.j()] = t.tile;
        }
        
        return new Board(dimension, newBoard);
    }

    // Vytvoří instanci PositionFactory pro výrobu pozic na tomto hracím plánu
    public PositionFactory positionFactory() {
        // Místo pro váš kód
        return new PositionFactory(dimension);
    }

    public static class TileAt {
        public final BoardPos pos;
        public final BoardTile tile;

        public TileAt(BoardPos pos, BoardTile tile) {
            this.pos = pos;
            this.tile = tile;
        }
    }
}

