package thedrake.ui;

import javafx.scene.layout.*;
import javafx.scene.paint.Color;
import thedrake.PlayingSide;
import thedrake.Troop;
import thedrake.TroopFace;

public class StackView extends Pane {
    private boolean clickable = true;
    private final BoardView boardView;

    public StackView(Troop troop, PlayingSide playingSide, BoardView boardView) {
        this.boardView = boardView;
        setPrefSize(100, 100);
        TileBackgrounds backgrounds = new TileBackgrounds();
        Background troopBackground = backgrounds.getTroop(troop, playingSide, TroopFace.AVERS);
        setBackground(troopBackground);
        setOnMouseClicked(e -> onClick());
    }

    private void onClick() {
        if (clickable) {
            setBorder(new Border(new BorderStroke(Color.BLACK, BorderStrokeStyle.SOLID, CornerRadii.EMPTY, new BorderWidths(3))));
            boardView.stackViewSelected();
        }
    }

    public void unClick() {
        setBorder(null);
    }

    public void setClickable(boolean clickable) {
        this.clickable = clickable;
    }

}
