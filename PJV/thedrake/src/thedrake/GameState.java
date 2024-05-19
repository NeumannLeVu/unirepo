package thedrake;

import java.io.PrintWriter;
import java.util.Optional;

public class GameState implements JSONSerializable {
    private final Board board;
    private final PlayingSide sideOnTurn;
    private final Army blueArmy;
    private final Army orangeArmy;
    private final GameResult result;

    public GameState(
            Board board,
            Army blueArmy,
            Army orangeArmy) {
        this(board, blueArmy, orangeArmy, PlayingSide.BLUE, GameResult.IN_PLAY);
    }

    public GameState(
            Board board,
            Army blueArmy,
            Army orangeArmy,
            PlayingSide sideOnTurn,
            GameResult result) {
        this.board = board;
        this.sideOnTurn = sideOnTurn;
        this.blueArmy = blueArmy;
        this.orangeArmy = orangeArmy;
        this.result = result;
    }

    public Board board() {
        return board;
    }

    public PlayingSide sideOnTurn() {
        return sideOnTurn;
    }

    public GameResult result() {
        return result;
    }

    public Army army(PlayingSide side) {
        if (side == PlayingSide.BLUE) {
            return blueArmy;
        }

        return orangeArmy;
    }

    public Army armyOnTurn() {
        return army(sideOnTurn);
    }

    public Army armyNotOnTurn() {
        if (sideOnTurn == PlayingSide.BLUE)
            return orangeArmy;

        return blueArmy;
    }

    public Tile tileAt(TilePos pos) {
        // Place for your code
        Optional<TroopTile> blueTroop = blueArmy.boardTroops().at(pos);
        if (blueTroop.isPresent()) {
            return blueTroop.get();
        }
        Optional<TroopTile> orangeTroop = orangeArmy.boardTroops().at(pos);
        if (orangeTroop.isPresent()) {
            return orangeTroop.get();
        }
        return board.at(pos);
    }

    private boolean canStepFrom(TilePos origin) {
        // Place for your code
        if (origin.equals(TilePos.OFF_BOARD) || !result.equals(GameResult.IN_PLAY)) {
            return false;
        }
        Army army = armyOnTurn();
        if (army.boardTroops().isPlacingGuards()) {
            return false;
        }
        Optional<TroopTile> troopPos = army.boardTroops().at(origin);
        return troopPos.isPresent();
    }

    private boolean canStepTo(TilePos target) {
        // Place for your code
        if (target.equals(TilePos.OFF_BOARD) || !result.equals(GameResult.IN_PLAY)) {
            return false;
        }
        return tileAt(target).canStepOn();
    }

    private boolean canCaptureOn(TilePos target) {
        // Place for your code
        if (target.equals(TilePos.OFF_BOARD) || !result.equals(GameResult.IN_PLAY)) {
            return false;
        }
        return armyNotOnTurn().boardTroops().at(target).isPresent();
    }

    public boolean canStep(TilePos origin, TilePos target) {
        return canStepFrom(origin) && canStepTo(target);
    }

    public boolean canCapture(TilePos origin, TilePos target) {
        return canStepFrom(origin) && canCaptureOn(target);
    }

    public boolean canPlaceFromStack(TilePos target) {
        // Place for your code
        if (target.equals(TilePos.OFF_BOARD) || !result.equals(GameResult.IN_PLAY)) {
            return false;
        }
        Army army = armyOnTurn();
        if (army.stack().isEmpty() || !canStepTo(target)) {
            return false;
        }
        if (!army.boardTroops().isLeaderPlaced()) {
            return target.row() == (sideOnTurn == PlayingSide.ORANGE ? board().dimension() : 1);
        }
        if (army.boardTroops().isPlacingGuards()) {
            TilePos leaderPosition = armyOnTurn().boardTroops().leaderPosition();
            return target.neighbours().contains(leaderPosition);
        }
        for (TilePos pos : target.neighbours()) {
            if (armyOnTurn().boardTroops().at(pos).isPresent()) {
                return true;
            }
        }
        return false;
    }

    public GameState stepOnly(BoardPos origin, BoardPos target) {
        if (canStep(origin, target))
            return createNewGameState(
                    armyNotOnTurn(),
                    armyOnTurn().troopStep(origin, target), GameResult.IN_PLAY);

        throw new IllegalArgumentException();
    }

    public GameState stepAndCapture(BoardPos origin, BoardPos target) {
        if (canCapture(origin, target)) {
            Troop captured = armyNotOnTurn().boardTroops().at(target).get().troop();
            GameResult newResult = GameResult.IN_PLAY;

            if (armyNotOnTurn().boardTroops().leaderPosition().equals(target))
                newResult = GameResult.VICTORY;

            return createNewGameState(
                    armyNotOnTurn().removeTroop(target),
                    armyOnTurn().troopStep(origin, target).capture(captured), newResult);
        }

        throw new IllegalArgumentException();
    }

    public GameState captureOnly(BoardPos origin, BoardPos target) {
        if (canCapture(origin, target)) {
            Troop captured = armyNotOnTurn().boardTroops().at(target).get().troop();
            GameResult newResult = GameResult.IN_PLAY;

            if (armyNotOnTurn().boardTroops().leaderPosition().equals(target))
                newResult = GameResult.VICTORY;

            return createNewGameState(
                    armyNotOnTurn().removeTroop(target),
                    armyOnTurn().troopFlip(origin).capture(captured), newResult);
        }

        throw new IllegalArgumentException();
    }

    public GameState placeFromStack(BoardPos target) {
        if (canPlaceFromStack(target)) {
            return createNewGameState(
                    armyNotOnTurn(),
                    armyOnTurn().placeFromStack(target),
                    GameResult.IN_PLAY);
        }

        throw new IllegalArgumentException();
    }

    public GameState resign() {
        return createNewGameState(
                armyNotOnTurn(),
                armyOnTurn(),
                GameResult.VICTORY);
    }

    public GameState draw() {
        return createNewGameState(
                armyOnTurn(),
                armyNotOnTurn(),
                GameResult.DRAW);
    }

    private GameState createNewGameState(Army armyOnTurn, Army armyNotOnTurn, GameResult result) {
        if (armyOnTurn.side() == PlayingSide.BLUE) {
            return new GameState(board, armyOnTurn, armyNotOnTurn, PlayingSide.BLUE, result);
        }

        return new GameState(board, armyNotOnTurn, armyOnTurn, PlayingSide.ORANGE, result);
    }

    @Override
    public void toJSON(PrintWriter writer) {
        writer.append("{");
        writer.append(JSONKey2String("result"));
        result.toJSON(writer);
        writer.append(",");

        writer.append(JSONKey2String("board"));
        board.toJSON(writer);
        writer.append(",");

        writer.append(JSONKey2String("blueArmy"));
        blueArmy.toJSON(writer);
        writer.append(",");

        writer.append(JSONKey2String("orangeArmy"));
        orangeArmy.toJSON(writer);
        writer.append("}");
    }
}
