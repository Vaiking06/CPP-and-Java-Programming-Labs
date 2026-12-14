import java.util.HashMap;

class Quiz{
	private String quizId;														//stores quizId
	private String title;														//stores title
	private int duration;														//stores duration of quiz
	private HashMap<String, Question> questions;								//stores all questions in the quiz

	public Quiz(String quizId, String title, int duration){						//public constructor
		this.quizId = quizId;
		this.title = title;
		this.duration = duration;
		questions = new HashMap<>();
	}
	
	public String getTitle(){													//getter for title
		return this.title;
	}

	public int getDuration(){													//getter for duration
		return this.duration;	
	}

	public boolean addQuestion(String id, Question q){							//method to add questions
		if (questions.get(id)!=null){
			return false;
		}
		else{
			questions.put(id, q);
			return true;
		}
	}
	
	public synchronized int getScore(String questionId, String answer){			//method to get score
		if (questions.get(questionId)==null){
			return -1;
		}
		else{
			return questions.get(questionId).getMark(answer);
		}
	}

	public synchronized boolean matchId(String id){								//method to check for matching id
		return this.quizId.equals(id);
	}
	
	public HashMap<String, Question> getQuestions(){							//method to get questions
		return questions;
	}
	
}
