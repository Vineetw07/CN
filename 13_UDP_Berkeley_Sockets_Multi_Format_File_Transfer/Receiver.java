import java.io.*;
import java.net.*;

public class Receiver {
    public static void main(String[] args) throws Exception {
        try (DatagramSocket socket = new DatagramSocket(5000)) {
            byte[] buffer = new byte[60000];
            System.out.println("Waiting for file...");
            DatagramPacket packet = new DatagramPacket(buffer, buffer.length);
            socket.receive(packet);
            InetAddress sender = packet.getAddress();
            int senderPort = packet.getPort();
            String fileName;
            long fileSize;
            try (DataInputStream header = new DataInputStream(
                    new ByteArrayInputStream(packet.getData(), packet.getOffset(), packet.getLength()))) {
                fileName = header.readUTF();
                fileSize = header.readLong();
            }
            try (FileOutputStream file = new FileOutputStream("received_" + new File(fileName).getName())) {
                long received = 0;
                int expectedSeq = 0;
                while (received < fileSize) {
                    packet = new DatagramPacket(buffer, buffer.length);
                    socket.receive(packet);
                    int seq;
                    byte[] content;
                    try (DataInputStream data = new DataInputStream(
                            new ByteArrayInputStream(packet.getData(), packet.getOffset(), packet.getLength()))) {
                        seq = data.readInt();
                        int len = data.readInt();
                        content = new byte[len];
                        data.readFully(content);
                    }
                    if (seq == expectedSeq) {
                        file.write(content);
                        received += content.length;
                        expectedSeq++;
                    }
                    ByteArrayOutputStream ackBytes = new ByteArrayOutputStream();
                    try (DataOutputStream ack = new DataOutputStream(ackBytes)) {
                        ack.writeInt(expectedSeq - 1);
                    }
                    byte[] ackData = ackBytes.toByteArray();
                    socket.send(new DatagramPacket(ackData, ackData.length, sender, senderPort));
                }
            }
            System.out.println("File received successfully.");
        }
    }
}
