package thedrake.ui;

import javafx.fxml.FXML;
import javafx.scene.control.Button;
import javafx.stage.Stage;

public class MainMenuController {
    @FXML
    private Button pvpButton;
    @FXML
    private Button pvcButton;
    @FXML
    private Button onlineGameButton;
    @FXML
    private Button exitButton;

    @FXML
    protected void onPvpPlayersButtonClick() {
        Stage primaryStage = (Stage) pvpButton.getScene().getWindow();
        PvPGame pvpGame = new PvPGame(primaryStage);
        pvpGame.newGame();
    }

    @FXML
    protected void onPvcButtonClick() {

    }

    @FXML
    protected void onOnlineGameButtonClick() {

    }

    @FXML
    protected void onExitButtonClick() {
        Stage stage = (Stage) exitButton.getScene().getWindow();
        stage.close();
    }
}