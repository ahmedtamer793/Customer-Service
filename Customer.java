// Class Customer
class Customer {
    private String name;
    private Ticket ticket;

    public Customer(String name, Ticket ticket) {
        this.name = name;
        this.ticket = ticket;
    }

    public String getName() {
        return name;
    }

    public Ticket getTicket() {
        return ticket;
    }
}