import java.util.HashMap;

class User{
	protected String userId;												//stores userId
	protected String name;													//stores name of user
	protected String email;													//stores email of user
	protected String password;												//stores password of user
	protected String type;													//stores type of the user
	protected HashMap<String, Integer> quizMarks;							//stores marks for each quiz

	public User(String userId, String name, String email, String password){	//public constructor
		this.userId = userId;
		this.name = name;
		this.email = email;
		this.password = password;
	}

	public String getUserId(){												//getter for user id
		return this.userId;
	}

	public boolean validated(String pass){									//validates password
		return (pass.equals(this.password));
	}

	public boolean matchId(String id){										//checks for matching user id
		return (id.equals(this.userId));
	}
	
	public boolean isAdmin(){												//checks if user is admin
		return this.type.equals("Admin");
	}

	public boolean isStudent(){												//checks if user is student
		return this.type.equals("Student");
	}
	
	public void setMarks(String QuizId, int marks){							//sets the marks for users quiz for given quizId
        	return;
	}
	public int getMarks(String QuizId){										//gets the marks scored by a user in a quiz
		return 0;
	}
}
