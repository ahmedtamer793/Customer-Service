import java.util.ArrayList;
import java.util.List;

// Class Service_Manager
class Service_Manager {
    private Ticket_Queue ticketQueue = new Ticket_Queue();
    private List<Service_Desk> desks = new ArrayList<>();
    private List<Customer> customers = new ArrayList<>();

    public Service_Manager(int numOfDesks) {
        for (int i = 1; i <= numOfDesks; i++) {
            desks.add(new Service_Desk(i));
        }
    }

    public Ticket registerCustomer(String name) {
        Ticket ticket = ticketQueue.generateNewTicket();
        Customer customer = new Customer(name, ticket);
        customers.add(customer);
        System.out.println("Customer " + name + " Got A Ticket NO. " + ticket.getTicketNumber());
        return ticket;
    }

    public void assignTicketToDesk(int deskID) {
        if (deskID <= 0 || deskID > desks.size()) {
            System.out.println("Invalid Desk ID");
            return;
        }
        if (ticketQueue.isEmpty()) {
            System.out.println("There's No Tickets In The Queue");
            return;
        }
        Service_Desk desk = desks.get(deskID - 1);
        if (desk.isAvailable()) {
            Ticket ticket = ticketQueue.callNextTicket();
            desk.assignTicket(ticket);
            System.out.println("Desk NO. " + deskID + " Is Now Serving Ticket NO. " + ticket.getTicketNumber());
        } else {
            System.out.println("Desk NO. " + deskID + " Is Busy");
        }
    }

    public void releaseDesk(int deskID) {
        if (deskID <= 0 || deskID > desks.size()) {
            System.out.println("Invalid Desk");
            return;
        }
        Service_Desk desk = desks.get(deskID - 1);
        if (!desk.isAvailable()) {
            System.out.println("Desk NO. " + deskID + " Finished Serving Ticket No." + desk.getCurrentTicket().getTicketNumber());
            desk.clearDesk();
        } else {
            System.out.println("Desk NO. " + deskID + " Is Already Free");
        }
    }

    public void showStatus() {
        System.out.println("\n==== System Status ====");
        System.out.println("Ticket In Queue : " + ticketQueue.getQueueSize());
        System.out.println("\n-----------------------");
        for (Service_Desk desk : desks) {
            System.out.print("Desk NO. " + desk.getDeskID() + " - ");
            if (desk.isAvailable()) {
                System.out.println("Available");
            } else {
                System.out.println("Serving Ticket NO. " + desk.getCurrentTicket().getTicketNumber());
            }
        }
        System.out.println("\n===================");
    }

    public int getQueueSize() { return ticketQueue.getQueueSize(); }
    public int getCustomerPosition(int ticketNumber) { return ticketQueue.findPosition(ticketNumber); }
    public int getNumberOfDesks() { return desks.size(); }

    public void assignTicketToNextAvailableDesk() {
        if (ticketQueue.isEmpty()) {
            System.out.println("There're No Tickets In The Queue.");
            return;
        }
        for (Service_Desk desk : desks) {
            if (desk.isAvailable()) {
                Ticket ticket = ticketQueue.callNextTicket();
                desk.assignTicket(ticket);
                System.out.println("Ticket NO. " + ticket.getTicketNumber() + " Has Been Assigned To Desk NO. " + desk.getDeskID());
                return;
            }
        }
        System.out.println("All Desks Are Currently Busy.");
    }
}
