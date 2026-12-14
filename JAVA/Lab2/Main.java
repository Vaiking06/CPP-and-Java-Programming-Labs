import java.util.HashMap;
import java.util.Scanner;

// Main Application Class
public class Main {
    public static void main(String[] args) {
        HashMap<String, Customer> customers = new HashMap<>();			//Hashmap to stpre all added customer
        HashMap<String, Product> inventory = new HashMap<>();			//Hashmap to store all added Products
        Helper helper = new Helper(System.out);					//Initialising a helper class object

        Scanner scanner = new Scanner(System.in);				//Initialising the scanner object
        helper.processCommands(scanner, customers, inventory);			//Calling process commands method from Helper
    }
}
