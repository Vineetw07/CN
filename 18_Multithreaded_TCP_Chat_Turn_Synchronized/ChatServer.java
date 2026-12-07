import java.io.*;
import java.net.*;

public class ChatServer {
    public static void main(String[] args) throws IOException {
        try (ServerSocket server = new ServerSocket(5000)) {
            System.out.println("Chat server started on port 5000");
            while (true) {
                Socket socket = server.accept();
                System.out.println("Client connected: " + socket.getInetAddress());
                new Thread(() -> {
                    try (Socket clientSocket = socket;
                         BufferedReader in = new BufferedReader(new InputStreamReader(clientSocket.getInputStream()));
                         PrintWriter out = new PrintWriter(clientSocket.getOutputStream(), true)) {
                        out.println("Connected to chat server!");
                        String msg;
                        while ((msg = in.readLine()) != null) {
                            System.out.println("Client: " + msg);
                            out.println("Server received: " + msg);
                            if (msg.equalsIgnoreCase("exit"))
                                break;
                        }
                    } catch (IOException e) {
                        System.out.println("Client disconnected.");
                    }
                }).start();
            }
        }
    }
}
