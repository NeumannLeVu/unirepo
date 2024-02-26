package lab02;

public enum NotebookCategory {
    BASIC("zakladni"),
    GAMING("herni"),
    OFFICE("kancelarsky"),
    PROFESSIONAL("profesionalni");
    
    private final String czText;

    private NotebookCategory(String czText) {
        this.czText = czText;
    }

    public String getCZText() {
        return this.czText;
    }

    @Override
    public String toString() {
        return "" + this.czText;
    }
}