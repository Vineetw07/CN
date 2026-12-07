import java.io.*;
import java.net.*;

public class ArithClient {
    public static void main(String[] args) throws Exception {
        try (Socket s = new Socket("localhost", 5000);
             BufferedReader in = new BufferedReader(new InputStreamReader(s.getInputStream()));
             PrintWriter out = new PrintWriter(s.getOutputStream(), true);
             BufferedReader kb = new BufferedReader(new InputStreamReader(System.in))) {
            System.out.print("Enter first number: ");
            double a = Double.parseDouble(kb.readLine());
            System.out.print("Enter second number: ");
            double b = Double.parseDouble(kb.readLine());
            System.out.print("Enter operator (+, -, *, /): ");
            String op = kb.readLine();
            out.println(a + " " + b + " " + op);
            System.out.println(in.readLine());
        }
    }
}
