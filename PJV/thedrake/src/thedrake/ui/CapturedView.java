package thedrake.ui;

import javafx.scene.layout.*;
import thedrake.PlayingSide;
import thedrake.Troop;
import thedrake.TroopFace;

public class CapturedView extends Pane {
    public CapturedView(Troop troop, PlayingSide playingSide) {
        setPrefSize(100, 100);
        TileBackgrounds backgrounds = new TileBackgrounds();
        Background troopBackground = backgrounds.getTroop(troop, playingSide, TroopFace.AVERS);
        setBackground(troopBackground);
    }
}

