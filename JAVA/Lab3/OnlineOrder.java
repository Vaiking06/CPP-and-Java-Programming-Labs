class OnlineOrder extends Order{
	
	public OnlineOrder(String orderId, String customerId, ShoppingCart myCart){		//public constructor
		super(orderId, customerId, myCart);						//calls the parent class constructor
	}

	@Override										//overriding processorder
	public boolean processOrder(String S){
                if (S.equals("CreditCard")){							//for creditcard payment
                        CreditCardPayment pay = new CreditCardPayment();
                        return pay.processPayment(calculateTotal());				//processes creditcard payment
                }
                else if (S.equals("PayPal")){							//for paypal payment
                        PayPalPayment pay = new PayPalPayment();
                        return pay.processPayment(calculateTotal());				//processes paypal payment
                }
        }
}
