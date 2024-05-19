package thedrake;

import java.io.PrintWriter;
import java.util.*;

public class BoardTroops implements JSONSerializable {
    private final PlayingSide playingSide;
    private final Map<BoardPos, TroopTile> troopMap;
    private final TilePos leaderPosition;
    private final int guards;

    public BoardTroops(PlayingSide playingSide) {
        // Place for your code
        this.playingSide = playingSide;
        this.troopMap = Collections.emptyMap();
        this.leaderPosition = TilePos.OFF_BOARD;
        this.guards = 0;
    }

    public BoardTroops(
            PlayingSide playingSide,
            Map<BoardPos, TroopTile> troopMap,
            TilePos leaderPosition,
            int guards) {
        // Place for your code
        this.playingSide = playingSide;
        this.troopMap = troopMap;
        this.leaderPosition = leaderPosition;
        this.guards = guards;
    }

    public Optional<TroopTile> at(TilePos pos) {
        // Place for your code
        if (pos instanceof BoardPos) {
            return Optional.ofNullable(troopMap.get((BoardPos) pos));
        }
        return Optional.empty();
    }

    public PlayingSide playingSide() {
        // Place for your code
        return playingSide;
    }

    public TilePos leaderPosition() {
        // Place for your code
        return leaderPosition;
    }

    public int guards() {
        // Place for your code
        return guards;
    }

    public boolean isLeaderPlaced() {
        // Place for your code
        return leaderPosition != TilePos.OFF_BOARD;
    }

    public boolean isPlacingGuards() {
        // Place for your code
        return isLeaderPlaced() && guards < 2;
    }

    public Set<BoardPos> troopPositions() {
        // Place for your code
        return troopMap.keySet();
    }

    public BoardTroops placeTroop(Troop troop, BoardPos target) throws IllegalArgumentException {
        // Place for your code
        if (at(target).isPresent()) {
            throw new IllegalArgumentException();
        }
        Map<BoardPos, TroopTile> newTroopMap = new HashMap<>(troopMap);
        TroopTile troopTile = new TroopTile(troop, playingSide, TroopFace.AVERS);
        newTroopMap.put(target, troopTile);
        if (!isLeaderPlaced()) {
            return new BoardTroops(playingSide, newTroopMap, target, 0);
        }
        if (isPlacingGuards()) {
            return new BoardTroops(playingSide, newTroopMap, leaderPosition, guards == 0 ? 1 : 2);
        }
        return new BoardTroops(playingSide, newTroopMap, leaderPosition, guards);
    }

    public BoardTroops troopStep(BoardPos origin, BoardPos target) {
        // Place for your code
        if (!isLeaderPlaced() || isPlacingGuards()) {
            throw new IllegalStateException("Cannot move troops before the leader is placed.");
        }
        if (at(origin).isEmpty() || at(target).isPresent()) {
            throw new IllegalArgumentException();
        }
        Map<BoardPos, TroopTile> newTroopMap = new HashMap<>(troopMap);
        newTroopMap.put(target, newTroopMap.remove(origin).flipped());
        return new BoardTroops(playingSide, newTroopMap, leaderPosition.equals(origin) ? target : leaderPosition, guards);
    }

    public BoardTroops troopFlip(BoardPos origin) {
        if (!isLeaderPlaced() || isPlacingGuards()) {
            throw new IllegalStateException("Cannot move troops before the leader is placed.");
        }
        if (at(origin).isEmpty()) {
            throw new IllegalArgumentException();
        }
        Map<BoardPos, TroopTile> newTroops = new HashMap<>(troopMap);
        TroopTile tile = newTroops.remove(origin);
        newTroops.put(origin, tile.flipped());
        return new BoardTroops(playingSide(), newTroops, leaderPosition, guards);
    }

    public BoardTroops removeTroop(BoardPos target) {
        // Place for your code
        if (!isLeaderPlaced() || isPlacingGuards()) {
            throw new IllegalStateException("Cannot move troops before the leader is placed.");
        }
        if (at(target).isEmpty()) {
            throw new IllegalArgumentException();
        }
        Map<BoardPos, TroopTile> newTroopMap = new HashMap<>(troopMap);
        newTroopMap.remove(target);
        return new BoardTroops(playingSide, newTroopMap, leaderPosition.equals(target) ? TilePos.OFF_BOARD : leaderPosition, guards);
    }

    @Override
    public void toJSON(PrintWriter writer) {
        writer.append("{").append(JSONKey2String("side"));
        playingSide.toJSON(writer);
        writer.append(",").append(JSONKey2String("leaderPosition"));
        leaderPosition.toJSON(writer);
        writer.append(",").append(JSONKey2String("guards")).append(Integer.toString(guards)).append(",");
        writer.append(JSONKey2String("troopMap")).append("{");

        List<BoardPos> keys = new ArrayList<>(troopMap.keySet());
        keys.sort(Comparator.comparing(BoardPos::toString));

        int len = keys.size();
        int cnt = 0;
        for (BoardPos boardPos : keys) {
            boardPos.toJSON(writer);
            writer.append(":");
            troopMap.get(boardPos).toJSON(writer);
            if (cnt < len-1) {
                writer.append(",");
            }
            cnt += 1;
        }
        writer.append("}}");
    }
}
