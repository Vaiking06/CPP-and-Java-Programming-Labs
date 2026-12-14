class Question{
	private String questionId;											//stores question Id
	private String text;												//stores question text
	private int points;													//stores points worth for question
	private String options;												//stores options for question
	private String correctAnswer;										//stores correct answer

	public Question(String questionId, String text, int points, String options, String correctAnswer){
		this.questionId = questionId;
		this.text = text;
		this.points = points;
		this.options = options;
		this.correctAnswer = correctAnswer;
	}

	public int getMark(String ans){										//method to get appropriate marks for given answer
		if (ans.equals(this.correctAnswer)){
			return points;
		}
		else{
			return 0;
		}
	}
	//public boolean matchId(String id){
	//	return this.questionId.equals(id);
	//}
}
