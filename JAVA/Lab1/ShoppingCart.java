import java.util.ArrayList;

class ShoppingCart{								//ShoppingCart object
	private ArrayList<Item> items;						//Stores the list of items in the cart
	
	public ShoppingCart(){							//Public Constructor for ShoppingCart
		items = new ArrayList<>();					//INitialises the list of items	
	}

	public void addItem(Item item){						//Function to add a new Item to the cart
		items.add(item);						//Adds the new Item to the items list
	}

	public void removeItem(String itemId){					//Function to remove an Item from the cart
		for (int i = 0 ; i < items.size() ; i++){			//Traverses the item list
			Item obj = items.get(i);				//Gets the item at the index i
			if (obj.compareId(itemId)){				//Compares the given itemId with the id of item from the list
				items.remove(i);				//Removes the item if the id matches
				break;						//breaks out of the loop
			}
		}
	}
	
	public ArrayList<Item> getItems(){
		return items;
	}
	
	/*public void viewCart(){							//Function to view the entirecart
		for (Item i: items){						//traverses the item list
			System.out.println(i.toString());			//Prints all details of each item in string format
		}
	}*/
	
	public double calculateTotal(){						//Function to calculate total price in this cart
		double ans=0;							//Initialises total cost as 0
		for (Item i: items){						//traverses the item list
			ans = ans + i.cost();					//Adds the total cost of each item
		}
		return ans;							//Returns the total price
	}
}

