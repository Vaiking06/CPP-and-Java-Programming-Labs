import java.util.HashMap;
import java.util.ArrayList;
import java.util.Scanner;

// Main Application Class
public class Main {
    public static void main(String[] args) {
        HashMap<String, Customer> customers = new HashMap<>();			//Hashmap to stpre all added customer
        HashMap<String, Product> inventory = new HashMap<>();			//Hashmap to store all added Products
        ArrayList<Customer> custlist = new ArrayList<>();			//ArrayList of customera
	Helper helper = new Helper(System.out);					//Initialising a helper class object

        Scanner scanner = new Scanner(System.in);				//Initialising the scanner object
	helper.processCommands(scanner, customers, inventory, custlist);	//Calling process commands method from Helper
    }
}
