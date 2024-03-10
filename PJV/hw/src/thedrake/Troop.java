package thedrake;

public class Troop {
    private final String name;
    private final Offset2D aversPivot;
    private final Offset2D reversPivot;

    public Troop(String name, Offset2D aversPivot, Offset2D reversPivot) {
        this.name = name;
        this.aversPivot = aversPivot;
        this.reversPivot = reversPivot;
    }

    public Troop(String name, Offset2D pivot) {
        this.name = name;
        this.aversPivot = this.reversPivot = pivot;
    }

    public Troop(String name) {
        this.name = name;
        this.aversPivot = this.reversPivot = new Offset2D(1, 1);
    }

    public String name() {
        return this.name;
    }

    public Offset2D pivot(TroopFace face) {
        return face == TroopFace.AVERS ? aversPivot : reversPivot;
    }
}
