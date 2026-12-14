import java.util.Scanner;

public class NumberGuessingGame {
    // Load the native library
    static {
        System.loadLibrary("numberGame");
    }

    // Declare the native method
    public native int generateRandomNumber(int min, int max);

    public static void main(String[] args) {
        NumberGuessingGame game = new NumberGuessingGame();
        Scanner scanner = new Scanner(System.in);

        // Generate a random number between 1 and 100
        int randomNumber = game.generateRandomNumber(1, 100);
        int guess = 0;

        System.out.println("Welcome to the Number Guessing Game!");
        System.out.println("Guess a number between 1 and 100:");

        // Game loop
        while (guess != randomNumber) {
            System.out.print("Enter your guess: ");
            guess = scanner.nextInt();

            if (guess < randomNumber) {
                System.out.println("Too low! Try again.");
            } else if (guess > randomNumber) {
                System.out.println("Too high! Try again.");
            } else {
                System.out.println("Congratulations! You've guessed the number!");
            }
        }

        scanner.close();
    }
}
