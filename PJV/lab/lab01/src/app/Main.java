// define its package
package app; 
import java.util.Scanner;

public class Main {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        System.out.print("Enter your a string: ");
        String userInput = scanner.nextLine();
        scanner.close();

        Greetings greeting = new Greetings(userInput);
        greeting.greet();
    }
}
