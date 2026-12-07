import java.io.*;
import java.net.*;

public class HelloServer {
    public static void main(String[] args) throws Exception {
        try (ServerSocket ss = new ServerSocket(5000)) {
            System.out.println("Waiting for client...");
            try (Socket s = ss.accept();
                 BufferedReader in = new BufferedReader(new InputStreamReader(s.getInputStream()));
                 PrintWriter out = new PrintWriter(s.getOutputStream(), true);
                 BufferedReader keyboard = new BufferedReader(new InputStreamReader(System.in))) {
                System.out.println("Client connected!");
                String msg;
                while (true) {
                    System.out.print("You: ");
                    msg = keyboard.readLine();
                    out.println(msg);
                    if (msg == null || msg.equalsIgnoreCase("bye")) break;
                    msg = in.readLine();
                    if (msg == null || msg.equalsIgnoreCase("bye")) {
                        System.out.println("Client disconnected.");
                        break;
                    }
                    System.out.println("Client: " + msg);
                }
            }
        }
    }
}
