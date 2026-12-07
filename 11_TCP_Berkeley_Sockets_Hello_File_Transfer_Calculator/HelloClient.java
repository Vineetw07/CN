import java.io.*;
import java.net.*;

public class HelloClient {
    public static void main(String[] args) throws Exception {
        try (Socket s = new Socket("localhost", 5000);
             BufferedReader in = new BufferedReader(new InputStreamReader(s.getInputStream()));
             PrintWriter out = new PrintWriter(s.getOutputStream(), true);
             BufferedReader keyboard = new BufferedReader(new InputStreamReader(System.in))) {
            String msg;
            while (true) {
                msg = in.readLine();
                if (msg == null || msg.equalsIgnoreCase("bye")) {
                    System.out.println("Server disconnected.");
                    break;
                }
                System.out.println("Server: " + msg);
                System.out.print("You: ");
                msg = keyboard.readLine();
                out.println(msg);
                if (msg == null || msg.equalsIgnoreCase("bye")) break;
            }
        }
    }
}
