package thedrake.ui;

import javafx.scene.control.ButtonType;
import javafx.scene.control.Dialog;

public class EndGameDialog extends Dialog<ButtonType> {
    public EndGameDialog(String victor, ButtonType newGameButton, ButtonType backToMenuButton) {
        super();
        setTitle("Hra byla dohrána!");
        setHeaderText("Vítězem je: " + victor);
        getDialogPane().getButtonTypes().addAll(newGameButton, backToMenuButton);
    }
}
