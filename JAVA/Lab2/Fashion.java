class Fashion extends Product{
	String size;

	Fashion(String itemID, String name, double price, int quantity, String s){	//Constructor for Fashion
		super(itemID, name, price, quantity, "Fashion");			//calls parent constructor
		size = s;								//sets size of this fashion item
	}
	
	public String toString(){                                               //Function to convert itemdetails to String
                return itemID + " " + name + " " + price + " " + quantity + " (Size: " + size + ")" ;      //Returns the required info String
        }

	public Fashion copy(){							//Function to copy this fashion item with quantity q
        	return new Fashion(this.itemID, this.name, this.price, 1, this.size);//returns a copy of this fashion item
        }
}
