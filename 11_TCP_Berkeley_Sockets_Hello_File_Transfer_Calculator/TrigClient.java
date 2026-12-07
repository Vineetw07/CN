import java.io.*;
import java.net.*;
import java.util.Scanner;

public class TrigClient {
    public static void main(String[] args) throws Exception {
        Socket s = new Socket("localhost", 5000);
        BufferedReader in = new BufferedReader(
            new InputStreamReader(s.getInputStream()));
        PrintWriter out = new PrintWriter(
            s.getOutputStream(), true);
        Scanner sc = new Scanner(System.in);
        System.out.print("Enter function (sin/cos/tan): ");
        String function = sc.nextLine();
        System.out.print("Enter angle in degrees: ");
        double angle = sc.nextDouble();
        out.println(function);
        out.println(angle);
        System.out.println(in.readLine());
        s.close();
        sc.close();
    }
}
