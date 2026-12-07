import java.io.*;
import java.net.*;

public class Receiver {
    public static void main(String[] args) throws Exception {
        try (ServerSocket server = new ServerSocket(5000)) {
            System.out.println("Waiting for media file (audio/video)...");
            try (Socket socket = server.accept();
                 DataInputStream in = new DataInputStream(socket.getInputStream())) {
                String fileName = in.readUTF();
                long size = in.readLong();
                try (FileOutputStream file = new FileOutputStream("received_" + fileName)) {
                    byte[] buffer = new byte[4096];
                    long remaining = size;
                    while (remaining > 0) {
                        int n = in.read(buffer, 0, (int) Math.min(buffer.length, remaining));
                        if (n == -1)
                            throw new EOFException("Transfer interrupted");
                        file.write(buffer, 0, n);
                        remaining -= n;
                    }
                }
                System.out.println("Media received: received_" + fileName);
            }
        }
    }
}
