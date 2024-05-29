package thedrake.ui;

import java.util.List;
import javafx.geometry.Insets;
import javafx.geometry.Pos;
import javafx.scene.Node;
import javafx.scene.control.Label;
import javafx.scene.layout.GridPane;
import thedrake.*;

public class BoardView extends GridPane implements TileViewContext {
    private GameState gameState;
    private ValidMoves validMoves;
    private TileView selected;
    private final PvPGame pvpGame;
    private final PlayerStack blueStack;
    private final PlayerStack orangeStack;
    private final CapturedList blueCapturedList;
    private final CapturedList orangeCapturedList;
    private boolean stackSelected;
    private final Label playerLabel;

    public BoardView(GameState gameState, Label playerLabel, PvPGame pvpGame, PlayerStack blueStack, PlayerStack orangeStack, CapturedList blueCapturedList, CapturedList orangeCapturedList) {
        this.gameState = gameState;
        this.validMoves = new ValidMoves(gameState);
        this.selected = null;
        this.pvpGame = pvpGame;
        this.blueStack = blueStack;
        this.orangeStack = orangeStack;
        this.blueCapturedList = blueCapturedList;
        this.orangeCapturedList = orangeCapturedList;
        this.playerLabel = playerLabel;

        PositionFactory positionFactory = gameState.board().positionFactory();
        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                BoardPos boardPos = positionFactory.pos(x, 3 - y);
                add(new TileView(boardPos, gameState.tileAt(boardPos), this), x, y);
            }
        }

        setHgap(5);
        setVgap(5);
        setPadding(new Insets(15));
        setAlignment(Pos.CENTER);
        updateStack(blueStack);
        updateStack(orangeStack);
    }

    @Override
    public void tileViewSelected(TileView tileView) {
        if (selected != null && selected != tileView)
            selected.unselect();

        selected = tileView;

        if (stackSelected) {
            PlayingSide playingSide = gameState.sideOnTurn();
            if (playingSide.equals(PlayingSide.BLUE)) {
                ((StackView) blueStack.getChildren().get(0)).unClick();
            }
            else {
                ((StackView) orangeStack.getChildren().get(0)).unClick();
            }
        }

        clearMoves();
        showMoves(validMoves.boardMoves(tileView.position()));
    }

    private void updateStack(PlayerStack playerStack) {
        List<Troop> stack = gameState.army(playerStack.getPlayingSide()).stack();
        playerStack.getChildren().clear();

        for ( int i = stack.size() - 1; i >= 0; i--) {
            StackView stackPlayer = new StackView(stack.get(i), playerStack.getPlayingSide(), this);
            stackPlayer.setClickable(i == 0 && gameState.armyOnTurn().side().equals(playerStack.getPlayingSide()));
            stackPlayer.setTranslateX(-i*10);
            playerStack.getChildren().add(stackPlayer);
        }
    }

    public void stackViewSelected() {
        if (selected != null) {
            selected.unselect();
            selected = null;
        }
        clearMoves();
        stackSelected = true;
        List<Move> stackValidMoves = validMoves.movesFromStack();
        showMoves(stackValidMoves);
    }

    @Override
    public void executeMove(Move move) {
        clearMoves();
        gameState = move.execute(gameState);
        GameState enemyGameState = new GameState(gameState.board(),
                                                 gameState.army(PlayingSide.BLUE),
                                                 gameState.army(PlayingSide.ORANGE),
                                                 gameState.armyNotOnTurn().side(),
                                                 gameState.result());
        validMoves = new ValidMoves(gameState);
        ValidMoves enemyValidMoves = new ValidMoves(enemyGameState);
        updateTiles();

        if (selected != null) {
            selected.unselect();
            selected = null;
        }

        if (stackSelected) {
            stackSelected = false;
        }
        else {
            if (gameState.result().equals(GameResult.VICTORY)) {
                pvpGame.finishedGameWindow(gameState.armyNotOnTurn().side().toString());
            }
            if (gameState.result().equals(GameResult.DRAW)) {
                pvpGame.finishedGameWindow("remíza");
            }
            blueCapturedList.show(gameState.army(PlayingSide.ORANGE).captured());
            orangeCapturedList.show(gameState.army(PlayingSide.BLUE).captured());
        }

        if (gameState.result().equals(GameResult.IN_PLAY)) {
//            if (enemyValidMoves.allMoves().isEmpty())
//                pvpGame.finishedGameWindow(gameState.armyOnTurn().side().toString());
            if (validMoves.allMoves().isEmpty())
                pvpGame.finishedGameWindow(gameState.armyNotOnTurn().side().toString());

        }

        updateStack(blueStack); updateStack(orangeStack);
        playerLabel.setText("Hráč na řadě: " + gameState.sideOnTurn().toString());
    }

    private void updateTiles() {
        for (Node node : getChildren()) {
            TileView tileView = (TileView) node;
            tileView.setTile(gameState.tileAt(tileView.position()));
            tileView.update();
        }
    }

    private void clearMoves() {
        for (Node node : getChildren()) {
            TileView tileView = (TileView) node;
            tileView.clearMove();
        }
    }

    private void showMoves(List<Move> moveList) {
        for (Move move : moveList)
            tileViewAt(move.target()).setMove(move);
    }

    private TileView tileViewAt(BoardPos target) {
        int index = (3 - target.j()) * 4 + target.i();
        return (TileView) getChildren().get(index);
    }
}
