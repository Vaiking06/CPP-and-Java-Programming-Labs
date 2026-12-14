import java.io.PrintStream;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Scanner;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

class Helper {
    	private PrintStream out;							//PrintStream object 

    	public Helper(PrintStream out) {
        	this.out = out;								//Sets the PrintStream object
    	}

    	public void print(String message) {						//Converts java syntax to python print syntax :)
        	out.println(message);
    	}

    	public void displayCart(ShoppingCart cart) {					//displayCart for given customer id, cart
        	//print("Items in Cart for " + customerId + ":");
        	for (Product item : cart.getProducts()) {				//traverses the cart
            		print(item.toString());						//prints the item
        	}
    	}

    	public void displayTotalPrice(String customerId, double total, boolean discount) {	//Function to display total price
		if (discount){
        		print("Total Price for " + customerId + " (with discount): " + total);	//If discount is appicable
    		}
		else{
			print("Total Price for " + customerId + ": " + total);		//If no discount
		}
    	}

    	public void displayCustomerInfo(Customer customer) {				//Function to display customer info
		String type;
		if (customer.getCart().getDiscount()){					//Discount is applicable
			type = " (Premium)";						//Premium customer
		}
		else{									//Discount is not applicabl
			type = " (Regular)";						//Regular customer
		}
        	print("Customer Info for " + customer.getCustomerId() + type + ":\nName: " + customer.getName() + "\nAddress: " + customer.getAddress());									//Prints the customer's info
    	}

    	public void processCommands(Scanner scanner, HashMap<String, Customer> customers, HashMap<String, Product> inventory, ArrayList<Customer> custList) {
        	int command = Integer.parseInt(scanner.nextLine());
		if (command > 100)							//Customer limit constrain
			print("INVALID_NUMBER_OF_CUSTOMERS");
		else{
			for (int i=0;i<command;i++){				
				String inputs[] = parseCommand(scanner.nextLine());	//getting required inputs
				String customerId = inputs[0];
				String name = inputs[1];
				String email = inputs[2];
				String address = inputs[3];
				String type = inputs[4];
				if (customers.get(custonerId)!=null){			//checking for duplicate customer id
					print("DUPLICATE_CUSTOMER_ID")
					continue;
				}
				if (type.equals("Regular")){				//regular customer
					RegularCustomer customer = new RegularCustomer(customerId, name, email, address);
					customers.put(customerId, customer);
					custList.add(customer);
				}
				else if (type.equals("Premium"){			//premium customer
					PremiumCustomer customer = new PremiumCustomer(customerId, name, email, address);
		                        customers.put(customerId, customer);
					custList.add(customer);
				}
				else{							//invalid customer 
					print("INVALID_CUSTOMER_TYPE");
				}
			}
		}
		command = Integer.parseInt(scanner.nextLine());
		if (command > 200)							//product limit constraint
			print("INVALID_NUMBER_OF_PRODUCTS");
		else{
			for (int i=0;i<command;i++){
				String inputs[] = parseCommand(scanner.nextLine());	//getting required inputs
				String productId = inputs[0];
				String type = inputs[1];
				String name = inputs[2];
				double price = Double.parseDouble(inputs[3]);
				int quantity = Integer.parseInt(inputs[4]);
				if (products.get(productId)!=null){			//checking for duplicate product if
					print("DUPLICATE_PRODUCT_ID");
					continue;
				}
				if (quantity <=0 || quantity > 500){			//quantity constraint
					print("INVALID_QUANTITY");
					continue;
				}
				if (type.equals("Electronics")){			//Electronics Product
					int warranty = Integer.parseInt(inputs[5]);
					if (warranty < 0 || warranty > 36){		//Warranty constraint
						print("INVALID_WARRANTY_PERIOD");
						continue;
					}
					else{
						Electronics product = new Electronics(productId, name, price, quantity, warranty);
						inventory.put(productId, product);
					}
				}
				else{							//Fashion product
					String size = inputs[5];
					if (size.equals("S")|| size.equals("M")|| size.equals("L")|| size.equals("XL")|| size.equals("XXL")){
						Fashion product = new Fashion(productId, name, price, quantity, size); 
						inventory.put(productId, product);
					}
					else{						//size constraint
						print("INVALID_SIZE");
						continue;
					}
				}
			}
		}
		command = Integer.parseInt(scanner.nextLine());
		for (int i=0;i<command;i++){
			String inputs[] = parseCommand(scanner.nextLine());
			String customerId = inputs[0];
			String productId = inputs[1];
			int quantity = Integer.parseInt(inputs[2]);
			Customer customer = customers.get(customerId);
			Product product = inventory.get(productId);
			if (customer==null){						//check for required customer
				print("INVALID_CUSTOMER_ID");
				continue;
			}
			if (product==null){						//check for required product
				print("INVALID_PRODUCT_ID");
				continue;
			}
			if (quantity<0 || !product.isAvailable(quantity)){		//quantity constraint
				print("INVALID_QUANTITY");
				continue;
			}
			if (!customer.getCart().hasSpace()){				//check if cart has space
				print("CART_LIMIT_EXCEEDED");
				continue;
			}
			customer.getCart().addItem(product.copy(quantity));	
		}
		for (int i=0;i<custList.size();i++){					//traversing the customers list
			Customer cust = custList.get(i);				//pronting the required data
			print("Customer: " + cust.getName() + " (" + cust.getType() + ")");
			print("Address: " + cust.getAddress());
			print("Shopping Cart:");
			ShoppingCart myCart = cust.getCart();
			displayCart(myCart);
			String S="Total";
			if (myCart.getDiscount())
				S = S + " (after 10% discount): ";
			else
				S = S + ": ";
			print(S + String.format("%.2f", myCart.calculateTotal()));
		}
		command = Integer.parseInt(scanner.nextLine());
		if (command > 50){							//number of orders constraint
			print("INVALID_NUMBER_OF_ORDERS");
		}
		else{
			for (int j=0;j<command;j++){
				String inputs[] = parseCommand(scanner.nextLine());
				String orderId = inputs[0];
				String customerId = inputs[1];
				String orderType = inputs[2];
				String paymentMode = inputs[3];
				Customer customer = customers.get(customerId);
				if (customer==null){					//check for required customer
		                        print("INVALID_CUSTOMER_ID");
		                        continue;
		                }
				if (!paymentMode.equals("CreditCard") && !paymentMode.equals("PayPal")){//check for valid payment method
					print("INVALID_PAYMENT_METHOD");
					continue;
				}
				if (!orderType.equals("Online") && !orderType.equals("InStore")){//check for vaid order type
					print("INVALID_ORDER_TYPE");
					continue;
				}
				ArrayList<Product> myCart = customer.getCart().getProducts();
				boolean flag = false;
				print("Processing Order " + orderId + " for " + customer.getName());
				for (int i=0;i<myCart.size();i++){
					if (!inventory.get(myCart.get(i).getID()).isAvailable(myCart.get(i).getQuantity())){
						print("OUT_OF_STOCK");
						flag = true;
						break;
					}
				}
				if (flag){
					continue;
				}
				for (int i=0;i<myCart.size();i++){
		                        inventory.get(myCart.get(i).getID()).decq(myCart.get(i).getQuantity());
		                }
				if (orderType.equals("Online")){				//for online order type
					OnlineOrder myOrder = new OnlineOrder(orderId, customerId, customer.getCart());
					if (paymentMode.equals("CreditCard")){			//for credit card
						print("Payment Method: Credit Card");
						if (myOrder.processOrder("CreditCard"))
							print("Payment Status: Successful");
					}
					else if (paymentMode.equals("PayPal")){			//for paypal
						PayPalPayment pay = new PayPalPayment();
						print("Payment Method: " + paymentMode);
						if (myOrder.processOrder("PayPal"))
		                                        print("Payment Status: Successful");
					}
					else{
		                        	print("INVALID_PAYMENT_METHOD");		//for invalid payment method
		                        }
				}
				else if (orderType.equals("InStore")){				//for instore order type
					InStoreOrder myOrder = new InStoreOrder(orderId, customerId, customer.getCart());
					if (paymentMode.equals("CreditCard")){			//fopr credit card
		                                print("Payment Method: Credit Card");
		                                if (myOrder.processOrder("CreditCard"))
		                                        print("Payment Status: Successful");
		                        }
		                        else if (paymentMode.equals("PayPal")){			//for paypal
		                                PayPalPayment pay = new PayPalPayment();
		                                print("Payment Method: " + paymentMode);
		                                if (myOrder.processOrder("PayPal"))
		                                        print("Payment Status: Successful");
		                        }
		                        else{
		                        	print("INVALID_PAYMENT_METHOD");		//for invalid payment method
		                        }
				}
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
