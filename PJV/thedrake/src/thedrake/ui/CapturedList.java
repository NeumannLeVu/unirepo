package thedrake.ui;

import javafx.scene.layout.HBox;
import thedrake.PlayingSide;
import thedrake.Troop;
import java.util.List;

public class CapturedList extends HBox {
    private final PlayingSide playingSide;

    public CapturedList(PlayingSide playingSide) {
        this.playingSide = playingSide;
    }

    public void show(List<Troop> captured) {
        getChildren().clear();
        setSpacing(10);
        for (Troop troop : captured) {
            CapturedView capturedView = new CapturedView(troop, playingSide);
            getChildren().add(capturedView);
        }
    }
}
