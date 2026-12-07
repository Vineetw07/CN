import java.io.*;
import java.net.*;

public class Receiver {
    public static void main(String[] args) throws Exception {
        DatagramSocket socket = new DatagramSocket(5000);
        byte[] buffer = new byte[60000];
        System.out.println("Waiting for file...");
        DatagramPacket packet = new DatagramPacket(
            buffer, buffer.length);
        socket.receive(packet);
        InetAddress sender = packet.getAddress();
        int senderPort = packet.getPort();
        DataInputStream header = new DataInputStream(
            new ByteArrayInputStream(
                packet.getData(), packet.getOffset(),
                packet.getLength()));
        String fileName = header.readUTF();
        long fileSize = header.readLong();
        header.close();
        FileOutputStream file = new FileOutputStream(
            "received_" + new File(fileName).getName());
        long received = 0;
        int expectedSeq = 0;
        while (received < fileSize) {
            packet = new DatagramPacket(buffer, buffer.length);
            socket.receive(packet);
            DataInputStream data = new DataInputStream(
                new ByteArrayInputStream(packet.getData(),
                    packet.getOffset(), packet.getLength()));
            int seq = data.readInt();
            int len = data.readInt();
            byte[] content = new byte[len];
            data.readFully(content);
            if (seq == expectedSeq) {
                file.write(content);
                received += len;
                expectedSeq++;
            }
            ByteArrayOutputStream ackBytes =
                new ByteArrayOutputStream();
            DataOutputStream ack = new DataOutputStream(ackBytes);
            ack.writeInt(expectedSeq - 1);
            byte[] ackData = ackBytes.toByteArray();
            socket.send(new DatagramPacket(
                ackData, ackData.length, sender, senderPort));
        }
        file.close();
        System.out.println("File received successfully.");
        socket.close();
    }
}
