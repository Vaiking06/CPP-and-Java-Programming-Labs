import java.util.ArrayList;
import java.util.HashMap;
import java.util.Scanner;
import java.util.regex.Pattern;
import java.util.regex.Matcher;
import java.io.PrintStream;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

class Helper{																					//Helper class
	private PrintStream out;																	//output stream 

	public Helper(PrintStream out){
		this.out = out;
	}

	public void print(String message){															//prnt function to print any message in the soecified output stream
		out.println(message);
	}
	
	public boolean checkPassword(String S){														//function to check for strong password
		boolean small=false;
		boolean big = false;
		boolean digit = false;
		boolean special = false;
		for (int i=0;i<S.length();i++){
			if (Character.isLowerCase(S.charAt(i))){											//check for lowercase
				small = true;
			}
			else if (Character.isUpperCase(S.charAt(i))){										//check for upper case
				big = true;
			}
			else if (Character.isDigit(S.charAt(i))) {											//check for digit
				digit = true;
			}
			else if (!Character.isLetterOrDigit(S.charAt(i))) {									//check for special character
				special = true;
			}
		}
		return (S.length()>=8) && small && big && digit && special;
	}
	
	public boolean checkEmail(String S){														//function to check for valid email
		for (int i=0;i<S.length();i++){
			if (S.charAt(i) == '@'){
				return true;
			}
		}
		return false;
	}
	
	public void run(Scanner scn, HashMap<String, User> userList, HashMap<String, Quiz> quizList){
		ExecutorService executor = Executors.newFixedThreadPool(8);							
		HashMap<String, User> loggedInUsers = new HashMap<>();									//hashmap of logged in users
		HashMap<String, QuizSession> currentQuizzes = new HashMap<>();							//hashmap of currently running quizSessions
		while (scn.hasNextLine()){
			String command = scn.nextLine();
			String inputs[] = parseCommand(command);
			/*System.out.println("length is: " + inputs.length);
			for (int i=0;i<inputs.length;i++){
				System.out.println(inputs[i]);
			}*/
			try{
				switch(inputs[0]){
					case "REGISTER_STUDENT":													//REGISTER_STUDENT command
						String userId = inputs[1];
						String name = inputs[2];
						String email = inputs[3];
						String password = inputs[4];
						if (userList.get(userId)!=null){
							print("Error: User ID "+  userId + " already exists");				//duplicate user
						}
						else{
							if (checkPassword(password) && checkEmail(email)){
								Student student = new Student(userId, name, email, password);
								userList.put(userId, student);
								print("Student Registered: " + userId + " " + name);
							}
							else if (!checkPassword(password)) {
								System.out.println("Error: Weak password");						//weak passowrd
							}
							else if (!checkEmail(email)) {
								System.out.println("Error: Invalid email format for " + email);//invalid email format
							}
						}
						break;
					case "REGISTER_ADMIN":													//REGISTER_ADMIN command
						userId = inputs[1];
	                    name = inputs[2];
	                    email = inputs[3];
	                    password = inputs[4];
	                    if (userList.get(userId)!=null){
	                    	print("Error: User ID " + userId + " already exists");			//duplicate user
	                    }
	                    else{
	                    	if (checkPassword(password) && checkEmail(email)){
	                            Admin admin = new Admin(userId, name, email, password);
	                         	userList.put(userId, admin);
	                            print("Admin Registered: " + userId + " " + name);
	                        }
	                        else if (!checkPassword(password)) {
								System.out.println("Error: Weak password");					//weak password
							}
							else if (!checkEmail(email)) {
								System.out.println("Error: Invalid email format for " + email);//invalid email format
							}
	                    }
	                    break;
					case "LOGIN":														//LOGIN command
						userId = inputs[1];
						if (loggedInUsers.get(userId)!=null){
							print("Error: User " + userId + " is alerady logged in");	//repeated login checl
						}
						else{
							password = inputs[2];
							if (userList.get(userId)!=null && userList.get(userId).validated(password)){
								loggedInUsers.put(userId, userList.get(userId));
								print("User " + userId + " logged in");
							}
							else{	
								print("Error: Invalid userId or password");				//invalid userid or password
							}
						}
						break;
						
					case "CREATE_MCQ_QUIZ":												//CREATE_MCQ_QUIZ command
						userId = inputs[1];
						if (loggedInUsers.get(userId)==null){
							print("Error: User " + userId + " is not logged in");
						}
						else if (loggedInUsers.get(userId).isAdmin()){
							String quizId = inputs[2];
							String title = inputs[3];
							int duration = Integer.parseInt(inputs[4]);
							if (quizList.get(quizId)!=null){
								print("Error: Quiz ID " + quizId + " already exists");	//duplicate quiz id
							}
							else{
								Quiz quiz = new Quiz(quizId, title, duration);
								quizList.put(quizId, quiz);
								print("MCQ Quiz Created: " + quizId + " " + title);
							}
						}
						else{
							print("Error: Access Denied for user " + userId);			//access denied
						}
						break;
					case "ADD_MCQ_QUESTION":											//ADD_MCQ_QUESTION command
						userId = inputs[1];
						if (loggedInUsers.get(userId)==null){
							print("Error: User " + userId + " is not logged in");		//Login before doing this command
						}
						else if (loggedInUsers.get(userId).isAdmin()){
							String quizId = inputs[2];
							String questionId = inputs[3];
							String text = inputs[4];
							int points = Integer.parseInt(inputs[5]);
							String options = inputs[6];
							String correctAns = inputs[7];
							Question quest = new Question(questionId, text, points, options, correctAns);
							if (quizList.get(quizId)!=null){
								int noOpts = options.split("\\;").length;
								if (noOpts < 2 || noOpts > 4){
									print("Error: Invalid number of options");			//invalid number of options
								}
								else{
									Quiz quiz = quizList.get(quizId);
									if (quiz.addQuestion(questionId, quest)){
										print("MCQ Question Added: " + questionId);
									}
									else{
										print("Error: Question ID " + questionId + " already exists");	//duplicate question id
									}
								}

							}
							else{
								print("Error: Invalid quizId");							//invalid quizId
							}
						}
						else{
							    print("Error: Access Denied for user " + userId);		//Access denied
						}
						break;
					
					case "START_QUIZ":													//START_QUIZ command
						userId = inputs[1];
						if (loggedInUsers.get(userId)==null){
							print("Error: User " + userId + " is not logged in");		//Login before doing this command
						}
						else if (loggedInUsers.get(userId).isStudent()){
							String quizId = inputs[2];
							if (quizList.get(quizId)!=null){
								if (currentQuizzes.get(userId)!=null && currentQuizzes.get(userId).getRunning()){
									if (currentQuizzes.get(userId).getQuizId().equals(quizId))
										print("Error: User " + userId + " has already started this quiz");	//already started quiz
									else
										print("Error: User " + userId + " is attempting another quiz");		//attempting another quiz
								}
								else if (userList.get(userId).getMarks(quizId)!=-1){
									print("Error: User " + userId + " has already finished this quiz");		//already finished this quiz
								}
								else{
										QuizSession myQuiz = new QuizSession(quizList.get(quizId).getDuration(), quizId, quizList.get(quizId).getQuestions());
										currentQuizzes.put(userId, myQuiz);
										executor.submit(myQuiz);
										userList.get(userId).setMarks(quizId, 0);
										print("Quiz Started: " + quizId + " " + quizList.get(quizId).getTitle() + " by " + userId);
								}
								
							}
							else{
								print("Error: Invalid quizId");									//invalid quiz id
							}
						}
						else{
							print("Error: Access Denied for user " + userId);				//Access denied
						}
						break;
						
					case "ANSWER_QUESTION":												//ANSWER_QUESTION command
						userId = inputs[1];
						if (loggedInUsers.get(userId)==null){
							print("Error: User " + userId + " is not logged out");		//Login before doing this command
						}
						else if (loggedInUsers.get(userId).isStudent()){
	                        String quizId = inputs[2];
							String questionId = inputs[3];
							String answer = inputs[4];
	                        if (quizList.get(quizId)!=null){
	                        	if (currentQuizzes.get(userId) == null){				//Not started quiz yet
	                        		print("Error: This quiz has not been started by user " + userId);
	                        	}
	                        	else if (userList.get(userId).getMarks(quizId)==-1){
	                        		print("Error: This quiz has not been started by user " + userId);
	                        	}
	                        	else if (currentQuizzes.get(userId).getQuizId().equals(quizId) && currentQuizzes.get(userId).getRan()){
	                        		print("Error: Cannot answer now: Quiz timed out");	//quiz time up
	                        	}
	                        	else if (!currentQuizzes.get(userId).getQuizId().equals(quizId) && currentQuizzes.get(userId).getRunning()){
	                        		print("User " + userId + " is attempting another quiz");	//attempting another quiz
	                        	}
	                        	else{
									int v = currentQuizzes.get(userId).getScore(questionId, answer);
									if (v==-1){
										print("Error: Invalid Question ID");			//invalid question id
									}
									else{
										userList.get(userId).setMarks(quizId, userList.get(userId).getMarks(quizId) + v);
										print("Answer Submitted for " + questionId + " by " + userId);
									}
								}
							}
							else{
                               	print("Error: Invalid quizId");							//Invalid quiz id
                            }
					    }
					    else{
					    	print("Error: Access Denied for user " + userId);			//ACcess denied
					    }
	            		break;
	            		
					case "VIEW_SCORE":												//VIEW_SCORE command
						userId = inputs[1];
						if (loggedInUsers.get(userId)==null){
							print("Error: User " + userId + " is not logged out");		//Login to view
						}
						else if (loggedInUsers.get(userId).isStudent()){
	                        String quizId = inputs[2];
                        	if (quizList.get(quizId)!=null){
                        		int score = userList.get(userId).getMarks(quizId);
                        		if (score==-1){
                        			print("Error: User did not attempt this quiz");		//Attempt quiz to view score
                        		}
                        		else{
									print("Score for "+userId+" in "+quizId+": "+score);
								}
							}
							else{
                                print("Error: Invalid quizId");					//Invalide quizId
                            }
	                     }
						else{
								print("Error: Access Denied for user " + userId);	//Access denied
						}
						break;
						
					case "LOGOUT":													//LOGOUT command
						userId = inputs[1];
						if (loggedInUsers.get(userId)==null){
							print("Error: User " + userId + " is alerady logged out");
						}
						else if(userList.get(userId)!=null){
							loggedInUsers.remove(userId);
							print("User " + userId + " logged out");
						}
						else{
							print("Error: Invalid userId or password");				//Invalid userId or password
						}
						break;
					case "EXIT":													//EXIT command
						scn.close();
						executor.shutdownNow();
						return;
					default:
						print("Error: Invalid command format");						//command format errors for inputs[0]
				}
			}
			catch(Exception e){
				//print(e.getMessage());
				print("Error: Invalid command format");							//Catched any other command format errrors
			}
		
		}
	}

	public String[] parseCommand(String command){									//Function to parse command
		ArrayList<String> tokens = new ArrayList<>();
		Matcher matcher = Pattern.compile("\"([^\"]*)\"|(\\S+)").matcher(command);

		while (matcher.find()){
			if (matcher.group(1)!=null){
				tokens.add(matcher.group(1));									//quoted strings
			}
			else{
				tokens.add(matcher.group(2));									//unquoted strings
			}
		}

		return tokens.toArray(new String[0]);
	}
}
