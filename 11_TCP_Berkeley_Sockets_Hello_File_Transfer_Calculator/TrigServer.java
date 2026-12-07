import java.io.*;
import java.net.*;

public class TrigServer {
    public static void main(String[] args) throws Exception {
        try (ServerSocket ss = new ServerSocket(5000)) {
            System.out.println("Server waiting for client...");
            try (Socket s = ss.accept();
                 BufferedReader in = new BufferedReader(new InputStreamReader(s.getInputStream()));
                 PrintWriter out = new PrintWriter(s.getOutputStream(), true)) {
                System.out.println("Client connected.");
                String function = in.readLine();
                double angle = Double.parseDouble(in.readLine());
                double radians = Math.toRadians(angle);
                double result;
                switch (function.toLowerCase()) {
                    case "sin":
                        result = Math.sin(radians);
                        break;
                    case "cos":
                        result = Math.cos(radians);
                        break;
                    case "tan":
                        if (Math.abs(Math.cos(radians)) < 1e-10) {
                            out.println("Undefined");
                            return;
                        }
                        result = Math.tan(radians);
                        break;
                    default:
                        out.println("Invalid function");
                        return;
                }
                out.println("Result = " + result);
                System.out.println("Calculation completed.");
            }
        }
    }
}
