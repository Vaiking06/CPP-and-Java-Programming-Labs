class PremiumCustomer extends Customer{
	PremiumCustomer(String customerId, String name, String email, String address){  //Public constructor
                super(customerId, name, email, address, true);                          //Calls the parent class constructor  
        }
}



