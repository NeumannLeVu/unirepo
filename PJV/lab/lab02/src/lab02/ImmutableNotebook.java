package lab02;

// set a new atribute on immutable class (final atributes)
public class ImmutableNotebook {
    private final String name;
    private final int price;
    private final NotebookCategory category;

    public ImmutableNotebook(String name, int price, NotebookCategory category) {
        this.name = name;
        this.price = price;
        this.category = category;
    }

    public ImmutableNotebook withPrice(int price) {
        return new ImmutableNotebook(this.name, price, this.category);
    }

    @Override // process by compilator
    public String toString() {
        return "Notebook name: " + this.name
            + "\nprice: " + this.price 
            + "\ncategory: " + this.category + "\n";
    }
}
