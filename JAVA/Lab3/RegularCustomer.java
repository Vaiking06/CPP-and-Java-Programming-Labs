class RegularCustomer extends Customer{
	RegularCustomer(String customerId, String name, String email, String address){ 	//Public constructor
                super(customerId, name, email, address, false);                         //Calls the parent class constructor  
        }
}
