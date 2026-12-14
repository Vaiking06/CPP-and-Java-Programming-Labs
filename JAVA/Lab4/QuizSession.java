import java.util.HashMap;

class QuizSession implements Runnable{												//Class implem,enting runnable
	private int duration;															//stores duration
	private boolean isrunning;														//keeps track if quiz is running or not
	private boolean hasran;															//keeps track if quiz has ran or not
	private String quizId;															//stores quiz id
	private HashMap<String, Question> questions;									//all questiosn for this quiz attempted by a user

	public QuizSession(int duration, String quizId, HashMap<String, Question> questions){
		this.duration = duration;
		this.isrunning = false;
		this.hasran = false;
		this.quizId = quizId;
		this.questions = new HashMap<>();
		this.questions.putAll(questions);
	}
	@Override																		//overiding run 
	public void run(){
		isrunning = true;
		try{
			Thread.sleep(duration * 60000);											//sleep for test duration
		}
		catch(InterruptedException e){
			//System.out.println(e.getMessage());
		}
		isrunning = false;															//stop running
		hasran = true;
	}
	
	public String getQuizId(){														//getter for quizId
		return quizId;
	}
	
	public boolean getRunning(){													//getter for isrunning
		return this.isrunning;
	}
	
	public boolean getRan(){														//getter for hasran
		return this.hasran;
	}
	
	public int getScore(String questionId, String answer){							//method to get score for an answer
		if (questions.get(questionId)==null){
			return -1;
		}
		else{
			int mark = questions.get(questionId).getMark(answer);
			questions.remove(questionId);
			return mark;
		}
	}
}
