import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Sender {
    public static void main(String[] args) throws Exception {
        Scanner sc = new Scanner(System.in);
        System.out.print("Receiver IP address: ");
        InetAddress ip = InetAddress.getByName(sc.nextLine());
        System.out.print("File path: ");
        File file = new File(sc.nextLine());
        if (!file.isFile()) {
            System.out.println("File not found.");
            sc.close();
            return;
        }
        DatagramSocket socket = new DatagramSocket();
        socket.setSoTimeout(1000);
        ByteArrayOutputStream headerBytes =
            new ByteArrayOutputStream();
        DataOutputStream header =
            new DataOutputStream(headerBytes);
        header.writeUTF(file.getName());
        header.writeLong(file.length());
        byte[] headerData = headerBytes.toByteArray();
        socket.send(new DatagramPacket(
            headerData, headerData.length, ip, 5000));
        FileInputStream input = new FileInputStream(file);
        byte[] buffer = new byte[40000];
        int count, seq = 0;
        while ((count = input.read(buffer)) != -1) {
            ByteArrayOutputStream bytes =
                new ByteArrayOutputStream();
            DataOutputStream data = new DataOutputStream(bytes);
            data.writeInt(seq);
            data.writeInt(count);
            data.write(buffer, 0, count);
            byte[] packetData = bytes.toByteArray();
            DatagramPacket packet = new DatagramPacket(
                packetData, packetData.length, ip, 5000);
            boolean acknowledged = false;
            while (!acknowledged) {
                socket.send(packet);
                try {
                    byte[] ackBuffer = new byte[100];
                    DatagramPacket ackPacket =
                        new DatagramPacket(ackBuffer, ackBuffer.length);
                    socket.receive(ackPacket);
                    DataInputStream ack = new DataInputStream(
                        new ByteArrayInputStream(ackPacket.getData(),
                            ackPacket.getOffset(), ackPacket.getLength()));
                    if (ack.readInt() == seq) {
                        acknowledged = true;
                    }
                } catch (SocketTimeoutException e) {
                    System.out.println("Resending packet " + seq);
                }
            }
            seq++;
        }
        input.close();
        socket.close();
        sc.close();
        System.out.println("File sent successfully.");
    }
}
