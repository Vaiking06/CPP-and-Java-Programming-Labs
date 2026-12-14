class Item{									//Item object
	private String itemID;							//Stores the unique ID of the item
	private String name;							//Stores the name of the item
	private double price;							//Stores the price of each piece of the item 
	private int quantity;							//Stores the quantity of the item

	public Item(String itemID, String name, double price, int quantity){	//public constructor for Item 
		this.itemID = itemID;						//sets the value for itemID of this item
		this.name = name;						//sets the value for name of this item
		this.price = price;						//sets the value for price of this item
		this.quantity = quantity;					//sets the value for quantity of this item
	}

	public String toString(){						//Function to convert itemdetails to String
		return itemID + " " + name + " " + price + " " + quantity;	//Returns the required info String
	}
	
	public boolean compareId(String id){					//Function to compare a given id
		return id.equals(itemID);					//Checks if the given id matches with this item's id
	}
	
	public double cost(){							//Function to calculate total cost of this item
		return price * quantity;					//Returns total cost of this item
	}
}
