import java.util.ArrayList;
import java.util.HashMap;

class ShoppingCart{								//ShoppingCart object
	private ArrayList<Product> items;					//Stores the list of items in the cart
	private boolean discount;	
	int size;
	public ShoppingCart(boolean disc){					//Public Constructor for ShoppingCart
		items = new ArrayList<>();
		discount = disc;						//Sets if the cart can avail a discount or not
		size=0;
	}

	public void addItem(Product item){					//Function to add a new Product to the cart
		String id = item.getID();
		for (int i=0;i<items.size();i++){
			if (items.get(i).compareId(id)){			//if item already exists
				items.get(i).incq(item.getQuantity());		//increase its quantity by 1
				return;
			}
		}
		items.add(item);						//Adds the new Product to the items list
		size = size+1;
	}

	public boolean getDiscount(){						//method to see if discount is applicable
		return discount;
	}

	public void removeProduct(String itemId){				//Function to remove an Product from the cart
		for (int i = 0 ; i < items.size() ; i++){			//Traverses the item list
			Product obj = items.get(i);				//Gets the item at the index i
			if (obj.compareId(itemId)){				//Compares the given itemId with the id of item from the list
				items.remove(i);				//Removes the item if the id matches
				break;						//breaks out of the loop
			}
		}
	}
	
	public ArrayList<Product> getProducts(){				//method to return list of products in this cart
		return items;
	}
	
	/*public void viewCart(){						//Function to view the entirecart
		for (Product i: items){						//traverses the item list
			System.out.println(i.toString());			//Prints all details of each item in string format
		}
	}*/
	
	public double calculateTotal(){						//Function to calculate total price in this cart
		double ans=0;							//Initialises total cost as 0
		//String s = "Total";
		for (Product i: items){						//traverses the item list
			ans = ans + i.cost();					//Adds the total cost of each item
		}
		if (discount){							//If discount is eligible
			ans = 0.9 * ans;					//10% discount is applied
			//s = s + " (after 10% discount)";
		}
		return ans;							//Returns the total price
	}

	public boolean hasSpace(){						//Function to check if cart limit has been reached
		return size<20;							//returns if cart has space
	}
}

