package thedrake;

import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.List;

public class TroopTile implements Tile, JSONSerializable{
    private final Troop troop;
    private final PlayingSide side;
    private final TroopFace face;

    public TroopTile(Troop troop, PlayingSide side, TroopFace face) {
        this.troop = troop;
        this.side = side;
        this.face = face;
    }

    public PlayingSide side() {
        return side;
    }

    public TroopFace face() {
        return face;
    }

    public Troop troop() {
        return troop;
    }

    @Override
    public boolean canStepOn() {
        return false;
    }

    @Override
    public boolean hasTroop() {
        return true;
    }

    @Override
    public List<Move> movesFrom(BoardPos pos, GameState state) {
        List<Move> results = new ArrayList<>();
        for (TroopAction troopAction : troop.actions(face)) {
            results.addAll(troopAction.movesFrom(pos, side, state));
        }
        return results;
    }

    public TroopTile flipped() {
        return face == TroopFace.AVERS ? new TroopTile(troop, side, TroopFace.REVERS)
                                       : new TroopTile(troop, side, TroopFace.AVERS);
    }

    @Override
    public void toJSON(PrintWriter writer) {
        writer.append("{").append(JSONKey2String("troop"));
        troop.toJSON(writer);
        writer.append(",");
        writer.append(JSONKey2String("side"));
        side.toJSON(writer);
        writer.append(",");
        writer.append(JSONKey2String("face"));
        face.toJSON(writer);
        writer.append("}");
    }
}
