import java.time.LocalDateTime;

class Test{

	public static void main(String[] args){
	
	String RESET = "\u001B[0m";
    String RED = "\u001B[31m";
    String GREEN = "\u001B[32m";
    String YELLOW = "\u001B[93m";
    String BLUE = "\u001B[94m";
    String BOLD = "\u001B[1m";
    String BLACK = "\u001B[30m";
    String GREENBG = "\u001B[102m";
	
	System.out.println(BOLD+"+----------------------------------------------------------------------------------------------+");
				    System.out.println("|                                     *** COMMAND FORMAT ***                                   |"+RESET);
				    System.out.println("+----------------------------------------------------------------------------------------------+");
					System.out.println("| * LOGIN <user-email> <password>                                                              |");
					System.out.println("| * LOGOUT                                                                                     |");
					System.out.println("| * REGISTER <name> <password> <mobile_number> <email-id>                                      |");
					System.out.println("| * CREATE_WMSLOT <date(dd-mm-yy)> <time(hh:mm)>                                               |");
					System.out.println("| * DELETE_WMSLOT <slot ID> <date(dd-mm-yy)> <time(hh:mm)>                                     |");
					System.out.println("| * GIVE_WMSLOT <slot ID> <to email-id> <date(dd-mm-yy)> <time(hh:mm)>                         |");
					System.out.println("| * RESPOND_REQUEST <requestID> <accept(y/n)> "+BLUE+"//types --> 1.VP Join Request, 2.give WMSlot"+RESET+"     |");
					System.out.println("| * USE_WMSLOT <slot ID> <date(dd-mm-yy)> <time(hh:mm)> <otp>                                  |");
					System.out.println("| * DISPLAY_WMSLOTS <date(dd-mm-yy)> <display only your slots(y/n)>                            |");
					System.out.println("| * DISPLAY_VPSLOTS <date(dd-mm-yy)> <time(hh:mm)> <from> <to> <show only your slots)y/n>      |");
					System.out.println("| * CREATE_VPSLOT <date(dd-mm-yy)> <time(hh:mm)> <from> <to>                                   |");
					System.out.println("| * JOIN_VPSLOT <slotID>                                                                       |");
					System.out.println("| * REMOVE_PARTNER <slotID> <partner email>                                                    |");
					System.out.println("| * LEAVE_VPSLOT <slotID>                                                                      |");
					System.out.println("| * DELETE_VPSLOT <slotID>                                                                     |");
					System.out.println("| * HELP                                                                                       |");
					System.out.println("| * EXIT                                                                                       |");
					System.out.println("| * RULES                                                                                      |");
					System.out.println("+----------------------------------------------------------------------------------------------+");
					System.out.println();
		System.out.println(BOLD+"+-------------------------------------------------------------------------------------------------------------------+");
    System.out.println("|                                                  *** RULES ***                                                    |");
    System.out.println("+-------------------------------------------------------------------------------------------------------------------+" +RESET);
	System.out.println("| "+BLUE + BOLD + "WASHING MACHINE RULES                                                                                             " + RESET + "|");
	System.out.println("|                                                                                                                   |");
	System.out.println("| " +YELLOW+BOLD+ "1. Points for Washes                                                                                              "+RESET + "|");
	System.out.println("|  -> Users earn 10 points for each successful wash                                                                 |");
	System.out.println("|  -> 10 points are deducted for unsuccessful washes                                                                |");
	System.out.println("|                                                                                                                   |");
	System.out.println("| " +YELLOW+BOLD+ "2. Semester Credits                                                                                               " + RESET + "|");
	System.out.println("|  -> Each user receives 12 credits per semester initially                                                          |");
	System.out.println("|                                                                                                                   |");
	System.out.println("| "+YELLOW+BOLD+ "3. Availing Credits                                                                                               "+ RESET+"|");
	System.out.println("|  -> Users can avail 1 credit using 50 points (which can be earned from 5 successful washes)                       |");
	System.out.println("|                                                                                                                   |");
	System.out.println("| "+YELLOW+BOLD+ "4. Credit Deduction                                                                                               "+ RESET+"|");
	System.out.println("|  -> 1 credit is deducted each time a user books a wash regardless of outcome of wash (successful or unsuccessful) |");
	System.out.println("|                                                                                                                   |");
	System.out.println("| "+YELLOW+BOLD+ "5. Asking for Slots                                                                                               " + RESET + "|");
	System.out.println("|  -> A user can ask for a slot from another user by requesting for it                                              |");
	System.out.println("|  -> The user who gave their slot regains back 1 credit                                                            |");
	System.out.println("|  -> The user who received the slot loses 1 credit                                                                 |");
	System.out.println("|                                                                                                                   |");
	System.out.println("| "+YELLOW+BOLD+ "6. Slot Deletion                                                                                                  " + RESET + "|");
	System.out.println("|  -> Users can cancel their booking anytime before 2 hours prior to their slot time                                |");
	System.out.println("|  -> On doing so, they will regain back their 1 credit                                                             |");
	System.out.println("|  -> You can also delete a slot less than 2 hours prior to your booking time                                       |");
	System.out.println("|  -> In such a case, you would get back your 1 credit, but 10 points will be deducted                              |");
	System.out.println("+-------------------------------------------------------------------------------------------------------------------+");
	System.out.println("| "+BLUE + BOLD + "VEHICLE POOLING RULES                                                                                             " + RESET+"|");
	System.out.println("|                                                                                                                   |");
	System.out.println("| "+YELLOW+BOLD+ "1. Joining a Pool                                                                                                 " + RESET + "|");
	System.out.println("|  -> To join a pool, users must send a join request                                                                |");
	System.out.println("|  -> Once accepted by the pool owneer, the user is added to the pool                                               |");
	System.out.println("|                                                                                                                   |");
	System.out.println("| "+YELLOW+BOLD + "2. Leaving a Pool                                                                                                 " + RESET + "|");
	System.out.println("|  -> Users can leave the pool, but must do so atleast 2 hours prior to departure                                   |");
	System.out.println("|  -> If a user leaves a pool less than 2 hours before departure, 20 points will be deducted                        |");
	System.out.println("|                                                                                                                   |");
	System.out.println("| "+YELLOW+BOLD+"3. Multiple Pools                                                                                                 " + RESET + "|");
	System.out.println("|  -> Users are allowed to join multiple pools                                                                      |");
	System.out.println("|                                                                                                                   |");
	System.out.println("| "+YELLOW+BOLD+"4. Points                                                                                                         " + RESET + "|");
	System.out.println("|  -> No points are awarded for participating in vehicle pooling                                                    |");
	System.out.println("+-------------------------------------------------------------------------------------------------------------------+");
	System.out.println("| "+BLUE+BOLD+ "LEADERBOARD                                                                                                       " + RESET + "|");
	System.out.println("|                                                                                                                   |");
	System.out.println("| "+YELLOW+BOLD+"1. Leaderboard Display                                                                                            " + RESET+ "|");
	System.out.println("|  -> The leaderboard shows the rankings of users registeres in ComPlan                                             |");
	System.out.println("|                                                                                                                   |");
	System.out.println("| "+YELLOW+BOLD+"2. Ranking Criteria                                                                                               " + RESET + "|");
	System.out.println("|  -> Rankings are based on each user's total points including those exchanged for credits                          |");
	System.out.println("|  -> Pointes deducted due to exits from vehicle pool deletion of washing machine slot will not be included         |");
	System.out.println("|                                                                                                                   |");
	System.out.println("| "+YELLOW+BOLD+ "3. Example                                                                                                        " + RESET + "|");
	System.out.println("|  -> If a user has 90 points, and they used 50 of those to buy an extra credit                                     |");
	System.out.println("|  -> Then, they will have only 40 credits, but their leaderboard ranking is based on original 90 points            |");
	System.out.println("|  -> If a user has 90 points, and they lost 20 points for leaving an pool late                                     |");
	System.out.println("|  -> Their leaderboard ranking is based on 70 points                                                               |");
	System.out.println("+-------------------------------------------------------------------------------------------------------------------+");
	System.out.println();
	double response = 15;
	System.out.println("+--------------------+");
	System.out.println("|"+GREENBG+BLACK+BOLD+"  Your credits: " + String.format("%2.0f", response) + "  "+RESET+"|");
	System.out.println("+--------------------+");
	System.out.println(LocalDateTime.now().toString());
	
	
	String[] data = "hello;;".split(";");
	System.out.println(data.length);
	for (int i=0;i<data.length;i++)
		System.out.println(data[i]);
	}
}
