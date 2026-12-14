abstract class Order{
	private String orderId;							//Attribuite to store order ID
	private String customerId;						//Attribute to store customer ID
	private ShoppingCart myCart;						//Attribute to store shopping cart of customer

	public Order(String orderId, String customerId, ShoppingCart myCart){	//public constructor
		this.orderId = orderId;						//sets the order id for this order
		this.customerId = customerId;					//sets the customner for this order
		this.myCart = myCart;						//sets the shoppingcart for this customer
	}

	abstract boolean processOrder(String S);				//abstract method to process this order

	public double calculateTotal(){						//function to calculate the total price
		return myCart.calculateTotal();					//returns the total rpice of the cart
	}
}
