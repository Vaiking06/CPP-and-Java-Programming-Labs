import java.util.HashMap;
class Admin extends User{															//Admin is a child class of user
        public Admin(String userId, String name, String email, String password){	//public constrictor
                super(userId, name, email, password);								//calls parent constructor
                this.type = "Admin";												//sets the type of the user as admin
        }
}
