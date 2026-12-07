import java.io.*;
import java.net.*;

public class FileReceiver {
    public static void main(String[] args) throws Exception {
        try (ServerSocket ss = new ServerSocket(5000)) {
            System.out.println("Waiting for sender...");
            try (Socket s = ss.accept();
                 DataInputStream in = new DataInputStream(s.getInputStream())) {
                String type = in.readUTF();
                String filename = in.readUTF();
                long size = in.readLong();
                try (FileOutputStream fos = new FileOutputStream("received_" + filename)) {
                    byte[] b = new byte[4096];
                    int n;
                    while (size > 0 && (n = in.read(b, 0, (int) Math.min(b.length, size))) != -1) {
                        fos.write(b, 0, n);
                        size -= n;
                    }
                }
                System.out.println("File received (" + type + "): " + filename);
            }
        }
    }
}
