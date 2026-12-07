import java.net.*;

public class TCPServer {
    public static void main(String[] args) throws Exception {
        try (ServerSocket server = new ServerSocket(5000)) {
            System.out.println("TCP Server listening on port 5000...");
            try (Socket client = server.accept()) {
                System.out.println("Client connected: " + client.getInetAddress());
            }
        }
    }
}
