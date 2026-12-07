import java.io.*;
import java.net.*;

public class ArithServer {
    public static void main(String[] args) throws Exception {
        try (ServerSocket ss = new ServerSocket(5000)) {
            System.out.println("Waiting for client...");
            try (Socket s = ss.accept();
                 BufferedReader in = new BufferedReader(new InputStreamReader(s.getInputStream()));
                 PrintWriter out = new PrintWriter(s.getOutputStream(), true)) {
                String msg;
                while ((msg = in.readLine()) != null) {
                    String[] p = msg.split(" ");
                    double a = Double.parseDouble(p[0]);
                    double b = Double.parseDouble(p[1]);
                    double result = 0;
                    switch (p[2]) {
                        case "+": result = a + b; break;
                        case "-": result = a - b; break;
                        case "*": result = a * b; break;
                        case "/":
                            if (b == 0) {
                                out.println("Cannot divide by zero");
                                continue;
                            }
                            result = a / b;
                            break;
                        default:
                            out.println("Invalid operator");
                            continue;
                    }
                    out.println("Result = " + result);
                }
            }
        }
    }
}
