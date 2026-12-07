import java.net.*;
import java.nio.charset.StandardCharsets;
import java.util.Scanner;

public class UDPChat {
    public static void main(String[] args) throws Exception {
        try (Scanner sc = new Scanner(System.in)) {
            System.out.print("Enter your port (e.g. 5001): ");
            int myPort = Integer.parseInt(sc.nextLine());
            System.out.print("Enter peer IP address: ");
            String peerIP = sc.nextLine();
            System.out.print("Enter peer port (e.g. 5002): ");
            int peerPort = Integer.parseInt(sc.nextLine());
            try (DatagramSocket socket = new DatagramSocket(myPort)) {
                InetAddress peer = InetAddress.getByName(peerIP);
                Thread receiver = new Thread(() -> {
                    byte[] buffer = new byte[2048];
                    try {
                        while (!socket.isClosed()) {
                            DatagramPacket packet = new DatagramPacket(buffer, buffer.length);
                            socket.receive(packet);
                            String msg = new String(
                                packet.getData(), packet.getOffset(),
                                packet.getLength(), StandardCharsets.UTF_8);
                            System.out.println("\nPeer: " + msg);
                            System.out.print("You: ");
                        }
                    } catch (Exception e) {
                        if (!socket.isClosed())
                            System.out.println("Receive error: " + e);
                    }
                });
                receiver.start();
                System.out.println("Chat started. Type exit to quit.");
                while (sc.hasNextLine()) {
                    String msg = sc.nextLine();
                    if (msg.equalsIgnoreCase("exit"))
                        break;
                    byte[] data = msg.getBytes(StandardCharsets.UTF_8);
                    DatagramPacket packet = new DatagramPacket(data, data.length, peer, peerPort);
                    socket.send(packet);
                }
            }
        }
    }
}
