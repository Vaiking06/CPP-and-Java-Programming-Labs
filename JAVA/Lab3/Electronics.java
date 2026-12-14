class Electronics extends Product{
	int WarrantyPeriod;
	
	Electronics(String itemID, String name, double price, int quantity, int Warranty){	//Constructor for ELectronics
		super(itemID, name, price, quantity, "Electronics");				//Calls parent constructoor
		WarrantyPeriod = Warranty;							//sets warranty of this electroncis componetn
	}	

	public String toString(){                                               		//Function to convert itemdetails to String
                return itemID + " " + name + " " + String.format("%.2f", price) + " Quantity: " + quantity;//Returns the required info String
        }
        
        public Electronics copy(int q){							//Function to copy electronics item with quantity q
        	return new Electronics(this.itemID, this.name, this.price, q, this.WarrantyPeriod);//returns a copy of this electronics product
        }
}
