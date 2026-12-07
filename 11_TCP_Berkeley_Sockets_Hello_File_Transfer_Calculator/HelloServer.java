import java.io.*;
import java.net.*;

public class HelloServer {
    public static void main(String[] args) throws Exception {
        ServerSocket ss = new ServerSocket(5000);
        System.out.println("Waiting for client...");
        Socket s = ss.accept();
        System.out.println("Client connected!");
        BufferedReader in = new BufferedReader(
            new InputStreamReader(s.getInputStream()));
        PrintWriter out = new PrintWriter(
            s.getOutputStream(), true);
        BufferedReader keyboard = new BufferedReader(
            new InputStreamReader(System.in));
        String msg;
        while (true) {
            System.out.print("You: ");
            msg = keyboard.readLine();
            out.println(msg);
            if (msg.equalsIgnoreCase("bye")) break;
            msg = in.readLine();
            if (msg == null || msg.equalsIgnoreCase("bye")) {
                System.out.println("Client disconnected.");
                break;
            }
            System.out.println("Client: " + msg);
        }
        s.close();
        ss.close();
    }
}
