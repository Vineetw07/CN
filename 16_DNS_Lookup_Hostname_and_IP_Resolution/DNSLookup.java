import java.net.InetAddress;
import java.util.Scanner;

public class DNSLookup {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        try {
            System.out.print("Enter URL or IP address: ");
            String input = sc.nextLine();
            InetAddress address = InetAddress.getByName(input);
            System.out.println("IP Address: " +
                address.getHostAddress());
            System.out.println("Host Name / URL: " +
                address.getCanonicalHostName());
        } catch (Exception e) {
            System.out.println("DNS lookup failed: " +
                e.getMessage());
        }
        sc.close();
    }
}
