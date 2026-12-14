class Product{									//Item object
	protected String itemID;						//Stores the unique ID of the item
	protected String name;							//Stores the name of the item
	protected double price;							//Stores the price of each piece of the item 
	protected int quantity;							//Stores the quantity of the item
	protected String type;

	public Product(String itemID, String name, double price, int quantity, String type){	//public constructor for Item 
		this.itemID = itemID;						//sets the value for itemID of this item
		this.name = name;						//sets the value for name of this item
		this.price = price;						//sets the value for price of this item
		this.quantity = quantity;					//sets the value for quantity of this item
		this.type = type;						//sets the type of the product
	}

	public Product copy(int q){						//returns a copy of this product
		return new Product(this.itemID, this.name, this.price, q, this.type);
	}
	
	public void decq(int q){						//increases quantity of this product by q
		quantity = quantity - q;
	}
	
	public void incq(int q){						//decreases quantity of this product by q
		quantity = quantity + q;
	}

	public String getID(){							//returns the ID of this product
		return itemID;
	}
	
	public String getType(){						//returns the type of this product 
		return type;
	}
	
	public int getQuantity(){						//returns the quntity of this product
		return quantity;
	}

	public String toString(){						//Function to convert itemdetails to String
		return itemID + " " + name + " " + price + " " + quantity;	//Returns the required info String
	}
	
	public String printProduct(){						//returns id and name of this product in string format
		return itemID + " " + name;
	}

	public boolean compareId(String id){					//Function to compare a given id
		return id.equals(itemID);					//Checks if the given id matches with this item's id
	}
	
	public double cost(){							//Function to calculate total cost of this item
		return price * quantity;					//Returns total cost of this item
	}

	public boolean canBuy(){						//Method to but the product
		if (quantity>0){						//if quantity is more than 0
			quantity--;						//decrements quantity to buy it
			return true;
		}
		else{								//else
			return false;						//cannot buy it
		}
	}

	public boolean isAvailable(int q){					//Checks if this product is sufficient in stock
		return (q<=quantity);
	}
}
