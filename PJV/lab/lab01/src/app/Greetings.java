package app;

public class Greetings {
    // final means it cannot be changed after declared and initialized
    // can be declared as:
    // a) private final String text = "Hello";
    // b) non-static initializator: {text = "Hello"};
    // c) static initializator: static {} (for static fields)
    //      * apply for all instances, created only once
    // d) in the constructor
    private final String text;    
    private static int count = 0;

    public Greetings(String text) {
        this.text = text;
        count++;
    }

    public String getText() {
        return text;    
    }

    public void greet() {
        System.out.println("Hello " + text + "!");
    }
}
