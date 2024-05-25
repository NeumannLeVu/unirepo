package thedrake.ui;

import javafx.geometry.Pos;
import javafx.scene.Scene;
import javafx.scene.control.ButtonType;
import javafx.scene.control.Label;
import javafx.scene.image.Image;
import javafx.scene.layout.*;
import javafx.scene.paint.Color;
import javafx.scene.text.Font;
import javafx.stage.Stage;
import thedrake.*;
import java.io.IOException;
import java.util.Optional;

public class PvPGame {
    private final Stage primaryStage;

    public PvPGame(Stage primaryStage) {
        this.primaryStage = primaryStage;
    }

    public void newGame() {
        GameState gameState = newGameState();

        VBox playingScreen = new VBox();
        HBox labelScreen = new HBox();
        HBox blueLine = new HBox(), orangeLine = new HBox();
        blueLine.setSpacing(20); orangeLine.setSpacing(20);

        String playerOnTurn = gameState.sideOnTurn().toString();
        Label playingLabel = new Label("Hráč na řadě: " + playerOnTurn);
        playingLabel.setFont(new Font("Arial", 30));
        playingLabel.setTextFill(Color.WHITE);
        labelScreen.getChildren().add(playingLabel);

        PlayerStack blueStack = new PlayerStack(PlayingSide.BLUE),
                    orangeStack = new PlayerStack(PlayingSide.ORANGE);

        CapturedList blueCapturedList = new CapturedList(PlayingSide.BLUE),
                     orangeCapturedList = new CapturedList(PlayingSide.ORANGE);

        blueLine.getChildren().addAll(blueStack, orangeCapturedList);
        blueLine.setAlignment(Pos.CENTER);
        orangeLine.getChildren().addAll(orangeStack, blueCapturedList);
        orangeLine.setAlignment(Pos.CENTER);

        BoardView boardView = new BoardView(gameState, playingLabel, this, blueStack, orangeStack, blueCapturedList, orangeCapturedList);

        Image backgroundImg = new Image(getClass().getResourceAsStream("/assets/TheGameBackground.png"));

        BackgroundImage background = new BackgroundImage(backgroundImg,
                BackgroundRepeat.NO_REPEAT,
                BackgroundRepeat.NO_REPEAT,
                BackgroundPosition.CENTER,
                new BackgroundSize(1200, 800, true, true, true, true));
        playingScreen.setBackground(new Background(background));

        playingScreen.getChildren().addAll(playingLabel,orangeLine, boardView, blueLine);
        playingScreen.setAlignment(Pos.CENTER);
        primaryStage.setScene(new Scene(playingScreen, primaryStage.getWidth(), primaryStage.getHeight()));
        primaryStage.show();
    }

    private static GameState newGameState() {
        Board board = new Board(4);
        PositionFactory positionFactory = board.positionFactory();
        board = board.withTiles(new Board.TileAt(positionFactory.pos(0, 1), BoardTile.MOUNTAIN),
                                new Board.TileAt(positionFactory.pos(3, 2), BoardTile.MOUNTAIN));
        return new StandardDrakeSetup().startState(board);
    }

    private static GameState newGameState2() {
        Board board = new Board(4);
        PositionFactory positionFactory = board.positionFactory();
        board = board.withTiles(new Board.TileAt(positionFactory.pos(1, 1), BoardTile.MOUNTAIN));
        return new StandardDrakeSetup().startState(board);
    }

    private static GameState sampleGameState() {
        Board board = new Board(4);
        PositionFactory positionFactory = board.positionFactory();
        board = board.withTiles(new Board.TileAt(positionFactory.pos(3, 1), BoardTile.MOUNTAIN));
        board = board.withTiles(new Board.TileAt(positionFactory.pos(0, 2), BoardTile.MOUNTAIN));
        return new StandardDrakeSetup().startState(board)
                .placeFromStack(positionFactory.pos(0, 0))
                .placeFromStack(positionFactory.pos(3, 3))
                .placeFromStack(positionFactory.pos(0, 1))
                .placeFromStack(positionFactory.pos(3, 2))
                .placeFromStack(positionFactory.pos(1, 0))
                .placeFromStack(positionFactory.pos(2, 3));
    }

    public void finishedGameWindow(String victor) {
        ButtonType newGameButton = new ButtonType("Nová hra"),
                   mainMenuButton = new ButtonType("Zpět na hlavní menu");
        EndGameDialog dialog = new EndGameDialog(victor, newGameButton, mainMenuButton);
        Optional<ButtonType> result = dialog.showAndWait();

        if (result.isPresent()) {
            if (result.get() == newGameButton) {
                newGame();
            }
            if (result.get() == mainMenuButton) {
                try {
                    switchToMainMenu();
                } catch (IOException ex) {
                    ex.printStackTrace();
                }
            }
        }
    }

    private void switchToMainMenu() throws IOException {
        TheDrakeApp drakeApp = new TheDrakeApp();
        drakeApp.start(primaryStage);
    }
}
