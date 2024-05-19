package thedrake.ui;

import javafx.scene.layout.StackPane;
import thedrake.PlayingSide;

public class PlayerStack extends StackPane {
    private final PlayingSide playingSide;

    public PlayerStack(PlayingSide playingSide) {
        this.playingSide = playingSide;
    }

    public PlayingSide getPlayingSide() {
        return playingSide;
    }
}
