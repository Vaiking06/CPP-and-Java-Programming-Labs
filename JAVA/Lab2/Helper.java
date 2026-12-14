import java.io.PrintStream;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Scanner;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

class Helper {
    private PrintStream out;								//PrintStream object 

    public Helper(PrintStream out) {
        this.out = out;									//Sets the PrintStream object
    }

    public void print(String message) {							//Converts java syntax to python print syntax :)
        out.println(message);
    }

    public void displayCart(String customerId, ShoppingCart cart) {			//Functions to displayCart for given customer id, cart
        print("Items in Cart for " + customerId + ":");
        for (Product item : cart.getProducts()) {					//traverses the cart
            print(item.toString());							//prints the item
        }
    }

    public void displayTotalPrice(String customerId, double total, boolean discount) {	//Function to display total price
	if (discount){
        	print("Total Price for " + customerId + " (with discount): " + total);	//If discount is appicable
    	}
	else{
		print("Total Price for " + customerId + ": " + total);			//If no discount
	}
    }

    public void displayCustomerInfo(Customer customer) {				//Function to display customer info
	String type;
	if (customer.getCart().getDiscount()){						//Discount is applicable
		type = " (Premium)";							//Premium customer
	}
	else{										//Discount is not applicabl
		type = " (Regular)";							//Regular customer
	}
        print("Customer Info for " + customer.getCustomerId() + type + ":\nName: " + customer.getName() + "\nAddress: " + customer.getAddress());									//Prints the customer's info
    }

    public void processCommands(Scanner scanner, HashMap<String, Customer> customers, HashMap<String, Product> inventory) {
        while (scanner.hasNextLine()) {							//Loop until commands are given
            String command = scanner.nextLine();					//Nextline is taken as command
            String[] inputs = parseCommand(command);					//inputs is an array of parsed commands
	    try{									//try block
		    switch (inputs[0]) {						//switch based on irst word

			case "ADD_ELECTRONICS":						//If command is ADD_ELECTRONICS
			    String itemId = inputs[1];				
		            String name = inputs[2];
		            double price = Double.parseDouble(inputs[3]);
		            int quantity = Integer.parseInt(inputs[4]);
			    int warr = Integer.parseInt(inputs[5]);
			    if (quantity<=0 || price<0){				//Case for invalid price or quantity
			    	print("Invalid value");
			    }
			    else{
				    Electronics item = new Electronics(itemId, name, price, quantity, warr);
				    inventory.put(itemId, item);
				    print("Electronics Item added: " + item.printProduct());
		            }
		            break;
		        case "ADD_FASHION":						//If command is ADD_FASHION
		            itemId = inputs[1];
		            name = inputs[2];
		            price = Double.parseDouble(inputs[3]);
		            quantity = Integer.parseInt(inputs[4]);
			    String size = inputs[5];
			    if (quantity<=0 || price<0){				//Case for invalid price or quantity
			    	print("Invalid value");
			    }
			    else{
				    Fashion item = new Fashion(itemId, name, price, quantity, size);
				    inventory.put(itemId, item);
				    print("Fashion Item added: " + item.printProduct());
			    }
		            break;
			
			case "ADD_REGULAR_CUSTOMER":					//If command is ADD_REGULAR_CUSTOMER
			    String customerId = inputs[1];
		            String customerName = inputs[2];
		            String email = inputs[3];
		            String address = inputs[4];
		            if (customers.get(customerId)!=null){			//If it is a duplicate customer
		            	print("Item ID " + customerId + " already exists in inventory");
		            }
		            else{
				    RegularCustomer rcustomer = new RegularCustomer(customerId, customerName, email, address);
				    customers.put(customerId, rcustomer);
				    print("Regular Customer added: " + customerId + " " + customerName);
			    }
			    break;
			    
		        case "ADD_PREMIUM_CUSTOMER":					//If command is ADD_PREMIUM_CUSTOMER
		            customerId = inputs[1];
		            customerName = inputs[2];
		            email = inputs[3];
		            address = inputs[4];
		            if (customers.get(customerId)!=null){			//If it is a duplicate customer
		            	print("Item ID " + customerId + " already exists in inventory");
		            }
		            else{
				    PremiumCustomer pcustomer = new PremiumCustomer(customerId, customerName, email, address);
				    customers.put(customerId, pcustomer);
				    print("Premium Customer added: " + customerId + " " + customerName);
			    }
			    break;

		        case "ADD_TO_CART":						//If command is ADD_TO_CART
		            customerId = inputs[1];
		            itemId = inputs[2];
		            Customer customer = customers.get(customerId);
		            Product item = inventory.get(itemId);
		            if (customer != null && item != null) {
				if (item.canBuy()){					//If item quantity is sufficient
					customer.getCart().addItem(item);		//Adds item to customer's cart
		                	print("Item " + itemId + " added to " + customerId + "'s cart");
				}
				else{
					print("Insufficient stock for Item ID " + itemId);//Insufficient stock error
				}
		            } 
		            else if(customer==null){					//If customer does not exist
		                print("Customer ID "+ customerId +" not found");
		            }
		            else if (item==null)					//If item does not exist
		            	print("Item ID "+ itemId +" not found in inventory");
		            break;

		        case "VIEW_CART":						//IF command is VIEW_CART
		            customerId = inputs[1];
		            customer = customers.get(customerId);
		            if (customer != null) {					//If customer exists
		                displayCart(customerId, customer.getCart());		//Displays the customer's cart
		            } 
		            else {
		                print("Customer ID "+ customerId +" not found");	//Customer is not found
		            }
		            break;

		        case "TOTAL_PRICE":						//If command is TOTAL_PRICE
		            customerId = inputs[1];
		            customer = customers.get(customerId);
		            if (customer != null) {					//If customer exists
		                double total = customer.getCart().calculateTotal();	//Calcuates total price of this customer
		                displayTotalPrice(customerId, total, customer.getCart().getDiscount());//Displays total price
		            } 
		            else {
		                print("Customer ID "+ customerId +" not found");	//Customer is not found
		            }
		            break;

		        case "VIEW_CUSTOMER":						//If command is VIEW_CUSTOMER
		            customerId = inputs[1];
		            customer = customers.get(customerId);
		            if (customer != null) {					//If customer exists
		                displayCustomerInfo(customer);				//Displays the customer's info
		            } 
		            else {
		                print("Customer ID "+ customerId +" not found");	//Customer is not found
		            }
		            break;

		        case "EXIT":							//If command is EXIT
		            scanner.close();						//closes the scannr object
		            return;

		        default:
		            print("Invalid command format");				//Gives invalid command error
		    }
	    }
	    catch(Exception e) {							//In case of an error in the specified command formats
	    	print("Invalid command format");					//Gives invalid command error
	    }
        }
    }

    // Helper method to parse commands with quoted strings
    private String[] parseCommand(String command) {					//Function to parsecommands
        ArrayList<String> tokens = new ArrayList<>();
        Matcher matcher = Pattern.compile("\"([^\"]*)\"|(\\S+)").matcher(command);
        
        while (matcher.find()) {
            if (matcher.group(1) != null) {
                // Add quoted strings
                tokens.add(matcher.group(1));
            } else {
                // Add unquoted words
                tokens.add(matcher.group(2));
            }
        }
        
        return tokens.toArray(new String[0]);						//returns the array of splitted commands
    }
}
