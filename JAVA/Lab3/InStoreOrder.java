class InStoreOrder extends Order{
        public InStoreOrder(String orderId, String customerId, ShoppingCart myCart){	//public constructor
		super(orderId, customerId, myCart);					//calls parent class constructor
	}
	
	@Override									//overrides process order
	public boolean processOrder(String S){
		if (S.equals("CreditCard")){						//for credit card payment
			CreditCardPayment pay = new CreditCardPayment();
			return pay.processPayment(calculateTotal());			//processes creditcard payment
		}
		else if (S.equals("PayPal")){						//for paypal payment
			PayPalPayment pay = new PayPalPayment();
			return pay.processPayment(calculateTotal());			//processes paypal payment
		}
        }
}
