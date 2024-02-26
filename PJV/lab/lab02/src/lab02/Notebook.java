package lab02;

public class Notebook {
    private String name;
    private int price;
    private NotebookCategory category;

    public Notebook(String name, int price, NotebookCategory category) {
        this.name = name;
        this.price = price;
        this.category = category;
    }

    public String getName() {
        return this.name;
    }

    public int getPrice() {
        return this.price;
    }

    public NotebookCategory getCategory() {
        return this.category;
    }

    public void setName(String name) {
        this.name = name;
    }

    public void setPrice(int price) {
        this.price = price;
    }

    public void setCategory(NotebookCategory category) {
        this.category = category;
    }

    @Override // process by compilator
    public String toString() {
        return "Notebook name: " + this.name 
            + "\nprice: " + this.price 
            + "\ncategory: " + this.category + "\n";
    }
}
