import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Sender {
    public static void main(String[] args) throws Exception {
        try (Scanner sc = new Scanner(System.in)) {
            System.out.print("Enter receiver IP (127.0.0.1 for same PC): ");
            String ip = sc.nextLine();
            System.out.print("Enter audio/video file path: ");
            File media = new File(sc.nextLine());
            if (!media.isFile()) {
                System.out.println("Media file not found.");
                return;
            }
            try (Socket socket = new Socket(ip, 5000);
                 DataOutputStream out = new DataOutputStream(socket.getOutputStream());
                 FileInputStream file = new FileInputStream(media)) {
                out.writeUTF(media.getName());
                out.writeLong(media.length());
                byte[] buffer = new byte[4096];
                int n;
                while ((n = file.read(buffer)) != -1) {
                    out.write(buffer, 0, n);
                }
                out.flush();
                System.out.println("Media file sent successfully.");
            }
        }
    }
}
