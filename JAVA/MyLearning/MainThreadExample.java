public class MainThreadExample{
	public static void main(String[] args){
		System.out.println("Main Thread Starts: " + Thread.currentThread().getName());
		Thread workerThread = new Thread(() -> {
			System.out.println("Worker Thread Starts: " + Thread.currentThread().getName());
			try{
				Thread.sleep(2000);
			}
			catch(InterruptedException e){
				e.printStackTrace();
			}
			System.out.println("Worker Thread ends: " + Thread.currentThread().getName());
		});
		System.out.println("We are now going to start the worker thread");
		workerThread.start();
		try{
			workerThread.join();
		}
		catch(InterruptedException e){
			e.printStackTrace();
		}
		System.out.println("Main Thread ends: " + Thread.currentThread().getName());
	}
}
