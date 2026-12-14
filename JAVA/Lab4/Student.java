import java.util.HashMap;
class Student extends User{
		HashMap<String, Integer> QuizMarks;											//stores marks scored by student for given quiz id
        public Student(String userId, String name, String email, String password){	//public constructor
                super(userId,name,email,password);									//cals the parent classs constructor
				this.type = "Student";												//sets the User's type as student
				QuizMarks = new HashMap<>();										//sinitiates the quizmarks hashmap
        }
        
        public void setMarks(String QuizId, int marks){								//function to set marks obtained for a quiz
        	QuizMarks.put(QuizId, marks);
        }
        
        public int getMarks(String QuizId){											//function to get marks scored in a quiz
        	if (QuizMarks.get(QuizId)==null){
        		return -1;
        	}
        	else{
        		return QuizMarks.get(QuizId);
        	}
        }
}
