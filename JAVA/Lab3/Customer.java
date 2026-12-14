class Customer{									//Customer object
        protected String customerId;						//Stores unique id of the customer 
        protected String name;							//Stores name of the customer
        protected String email;							//Stores email of the customer
        protected String address;						//Stores addresss of the customer
        protected ShoppingCart MyCart;						//Stores the shopping cart of this customer
	protected String type;

        Customer(String customerId, String name, String email, String address, boolean disc){//Public constructor
                this.customerId = customerId;					//sets the value for customer id
                this.name = name;						//sets the value for customer name
                this.email = email;						//sets the email of this customer
                this.address = address;						//sets the address of this customer
                MyCart = new ShoppingCart(disc);				//Initialises a new shopping cart
		if (disc)
			type = "Premium";					//sets type to premium for 10% discount
		else
			type = "Regular";					//sets type to regular
        }

        public String getName(){						//Function to get customer's name
                return name;							//returns name of this customer
        }

        public String getAddress(){						//Function to get customer's address
                return address;							//returns address of this customer
        }

	public String getType(){						//Function to get type of customer
		return type;							//return regular or premium
	}
        
        public String getCustomerId(){						//Getter for CustomerID
        	return customerId;						//returns customerId of this Customer
        }

        public void veiwCustomerInfo(){						//Function to view customer info
                System.out.println(name + " " + address);			//Prints the name and address of this customer
        }

        public ShoppingCart getCart(){						//Function to get the shopping cart of this customer
                return MyCart;							//Returns the cart of this customer
        }
}
