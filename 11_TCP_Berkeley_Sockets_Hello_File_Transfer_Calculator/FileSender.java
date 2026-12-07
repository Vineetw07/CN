import java.io.*;
import java.net.*;

public class FileSender {
    public static void main(String[] args) throws Exception {
        try (BufferedReader br = new BufferedReader(new InputStreamReader(System.in))) {
            System.out.print("Enter file path: ");
            File file = new File(br.readLine());
            if (!file.isFile()) {
                System.out.println("File not found!");
                return;
            }
            try (Socket s = new Socket("localhost", 5000);
                 DataOutputStream out = new DataOutputStream(s.getOutputStream());
                 FileInputStream fis = new FileInputStream(file)) {
                String name = file.getName();
                String type = name.toLowerCase().endsWith(".txt") ? "text" : "binary";
                out.writeUTF(type);
                out.writeUTF(name);
                out.writeLong(file.length());
                byte[] b = new byte[4096];
                int n;
                while ((n = fis.read(b)) != -1) {
                    out.write(b, 0, n);
                }
                out.flush();
                System.out.println("File sent successfully!");
            }
        }
    }
}
