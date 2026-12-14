class CreditCardPayment implements Payment{
	@Override							//overrides processpayment of Payment interface
	public boolean processPayment(double amount){
		//Here we are basically "Handling the specific payment processing logic" of CreditCardPayment :)	
		return true;						//return true
	}
}
