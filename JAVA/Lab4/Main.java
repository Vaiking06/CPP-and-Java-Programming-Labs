import java.util.HashMap;
import java.util.Scanner;
public class Main{
	public static void main(String[] args){												//main function
		HashMap<String, User> userList = new HashMap<>();								//list of users
		HashMap<String, Quiz> quizList = new HashMap<>();								//list of quizzes
		Helper helper = new Helper(System.out);											//instantiation helper object with System.out
		helper.run(new Scanner(System.in), userList, quizList);							//running helper 
	}
}
