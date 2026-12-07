import java.io.*;
import java.net.*;
import java.util.Scanner;

public class ChatClient {
    public static void main(String[] args) throws IOException {
        try (Scanner sc = new Scanner(System.in)) {
            System.out.print("Enter server IP address: ");
            String ip = sc.nextLine();
            try (Socket socket = new Socket(ip, 5000);
                 BufferedReader in = new BufferedReader(new InputStreamReader(socket.getInputStream()));
                 PrintWriter out = new PrintWriter(socket.getOutputStream(), true)) {
                Thread receiver = new Thread(() -> {
                    try {
                        String msg;
                        while ((msg = in.readLine()) != null) {
                            System.out.println("\n" + msg);
                        }
                    } catch (IOException e) {
                        System.out.println("Connection closed.");
                    }
                });
                receiver.start();
                System.out.println("Type messages ('exit' to quit):");
                while (sc.hasNextLine()) {
                    String msg = sc.nextLine();
                    out.println(msg);
                    if (msg.equalsIgnoreCase("exit"))
                        break;
                }
            }
        }
    }
}
