class Customer{									//Customer object
        private String customerId;							//Stores unique id of the customer 
        private String name;							//Stores name of the customer
        private String email;							//Stores email of the customer
        private String address;							//Stores addresss of the customer
        private ShoppingCart MyCart;						//Stores the shopping cart of this customer

        Customer(String customerId, String name, String email, String address){	//Public constructor
                this.customerId = customerId;					//sets the value for customer id
                this.name = name;						//sets the value for customer name
                this.email = email;						//sets the email of this customer
                this.address = address;						//sets the address of this customer
                MyCart = new ShoppingCart();					//Initialises a new shopping cart
        }

        public String getName(){						//Function to get customer's name
                return name;							//returns name of this customer
        }

        public String getAddress(){						//Function to get customer's address
                return address;							//returns address of this customer
        }
        
        public String getCustomerId(){
        	return customerId;
        }

        public void veiwCustomerInfo(){						//Function to view customer info
                System.out.println(name + " " + address);			//Prints the name and address of this customer
        }

        public ShoppingCart getCart(){					//Function to get the shopping cart of this customer
                return MyCart;							//Returns the cart of this customer
        }
}
