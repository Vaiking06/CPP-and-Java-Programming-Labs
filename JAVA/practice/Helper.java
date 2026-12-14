import java.io.PrintStream;
import java.util.HashMap;
import java.util.ArrayList;
import java.util.Scanner;

class Helper{
	private PrintStream out;

	public Helper(PrintStream out){
		this.out = out;
	}

	public void print(String msg){
		out.println(msg);
	}

	public void process(){
		Scanner scn = new Scanner(System.in);
		String command;
		while (scn.hasNextLine()){
			try{
				command = scn.next();
				if (command.equals("EXIT")){
					scn.close();
					return;
				}
				else if (command.equals("LOGIN")){
					String name = scn.next("\"([^\"]*)\"");
					//String name = scn.next("\"");
					int rno = scn.nextInt();
					print(name + rno);
				}
				else{
					print("Invalid cmd");
					continue;
				}
				//print("Command Taken Successfully");
			}
			catch(Exception e){
				print("Invalid Command");
				scn.nextLine();
			}
		}
	}
}

