class PayPalPayment implements Payment{
	@Override							//overrides processpayment of Payment interface
	public boolean processPayment(double amount){		
		//Here we are basically "Handling the specific payment processing logic" of PayPalPayment :)
		return true;						//return true
	}
}
