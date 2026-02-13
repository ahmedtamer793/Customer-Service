import java.util.*;
import java.io.*;
import java.util.regex.*;
// Main Application Class
public class Main {
    private static Scanner scanner = new Scanner(System.in);

    public static void saveCustomerToFile(String name, String phone, int ticketNumber) {
        try (FileWriter fw = new FileWriter("customers.txt", true);
             BufferedWriter bw = new BufferedWriter(fw);
             PrintWriter out = new PrintWriter(bw)) {
            out.println("Name : " + name + " | Ticket NO. : " + ticketNumber + " | Phone Number : " + phone);
        } catch (IOException e) {
            System.out.println("Error Opening File.");
        }
    }

    public static int validation(int min, int max) {
        int value;
        while (true) {
            try {
                value = Integer.parseInt(scanner.nextLine());
                if (value < min || value > max) {
                    System.out.println("Value out of range (" + min + " - " + max + "). Try again:");
                } else {
                    return value;
                }
            } catch (NumberFormatException e) {
                System.out.println("Invalid input. Please enter a number.");
            }
        }
    }

    public static void generateDailyReport() {
        File file = new File("customers.txt");
        if (!file.exists()) {
            System.out.println("No report data available yet.");
            return;
        }
        try (BufferedReader br = new BufferedReader(new FileReader(file))) {
            System.out.println("==== Daily Report ====");
            String line;
            int count = 0;
            while ((line = br.readLine()) != null) {
                System.out.println(line);
                count++;
            }
            System.out.println("--------------------");
            System.out.println("Total Customers Served Today : " + count);
            System.out.println("--------------------");
        } catch (IOException e) {
            System.out.println("Error Reading File.");
        }
    }

    public static void customerMenu(String name, String phone, Service_Manager manager) {
        boolean running = true;
        int myTicket = 0;
        while (running) {
            System.out.println("\n===== Customer Menu ====");
            System.out.println("[1.] Book A New Ticket");
            System.out.println("[2.] Check My Ticket Status");
            System.out.println("[3.] Show General System Status");
            System.out.println("[4.] Exit");
            System.out.print("Enter Your Choice: ");
            int choice = validation(1, 4);

            switch (choice) {
                case 1 -> {
                    System.out.println("Ticket Booked Successfully for " + name);
                    Ticket bookedTicket = manager.registerCustomer(name);
                    myTicket = bookedTicket.getTicketNumber();
                    saveCustomerToFile(name, phone, myTicket);
                }
                case 2 -> {
                    if (myTicket == 0) {
                        System.out.println("You Haven't Booked A Ticket Yet.");
                    } else {
                        int position = manager.getCustomerPosition(myTicket);
                        if (position > 0) {
                            System.out.println("Your Ticket Number Is : " + myTicket);
                            System.out.println("There're " + (position - 1) + " Customer Ahead Of You.");
                            System.out.println("Estimated Waiting Time : " + ((position - 1) * 5) + " Minutes.");
                        } else {
                            System.out.println("Your Ticket " + myTicket + " is being served or done.");
                        }
                    }
                }
                case 3 -> manager.showStatus();
                case 4 -> {
                    System.out.println("Goodbye " + name);
                    running = false;
                }
            }
        }
    }

    public static void adminMenu(Service_Manager manager) {
        boolean running = true;
        while (running) {
            System.out.println("\n==== Branch Manager Menu ====");
            System.out.println("[1.] Show Desks Status");
            System.out.println("[2.] Call Next Ticket To First Available Desk");
            System.out.println("[3.] Call Next Ticket To Specific Desk");
            System.out.println("[4.] Release A Desk");
            System.out.println("[5.] Show Queue Size");
            System.out.println("[6.] Daily Report");
            System.out.println("[7.] Exit");
            int choice = validation(1, 7);

            switch (choice) {
                case 1 -> manager.showStatus();
                case 2 -> manager.assignTicketToNextAvailableDesk();
                case 3 -> {
                    System.out.print("Enter Desk ID: ");
                    manager.assignTicketToDesk(validation(1, manager.getNumberOfDesks()));
                }
                case 4 -> {
                    System.out.print("Enter Desk ID to Release: ");
                    manager.releaseDesk(validation(1, manager.getNumberOfDesks()));
                }
                case 5 -> System.out.println("Current Ticket In Queue : " + manager.getQueueSize());
                case 6 -> generateDailyReport();
                case 7 -> running = false;
            }
        }
    }

    public static void main(String[] args) {
        Service_Manager manager = new Service_Manager(3);
        boolean running = true;
        Pattern namePattern = Pattern.compile("^[a-zA-Z ]+$");
        Pattern phonePattern = Pattern.compile("^(010|011|012|015)[0-9]{8}$");

        while (running) {
            System.out.println("\n==== Welcome To Ticket System ====");
            System.out.println("[1.] Customer");
            System.out.println("[2.] Branch Manager");
            System.out.println("[3.] Exit");
            System.out.print("Enter Your Choice: ");
            int role = validation(1, 3);

            if (role == 1) {
                String name, phone;
                while (true) {
                    System.out.print("Enter Your Name: ");
                    name = scanner.nextLine();
                    if (!name.isEmpty() && namePattern.matcher(name).matches()) break;
                    System.out.println("Invalid Name. Use Letters and Spaces Only.");
                }
                while (true) {
                    System.out.print("Enter Your Phone Number: ");
                    phone = scanner.nextLine();
                    if (phonePattern.matcher(phone).matches()) break;
                    System.out.println("Invalid Phone Format (01x-xxxxxxxx).");
                }
                System.out.println("Welcome " + name);
                customerMenu(name, phone, manager);
            } else if (role == 2) {
                adminMenu(manager);
            } else {
                System.out.println("Exiting System .... GoodBye.");
                running = false;
            }
        }
    }
}