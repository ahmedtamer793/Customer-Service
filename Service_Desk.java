// Class Service_Desk
class Service_Desk {
    private int deskID;
    private Ticket currentTicket;
    private boolean available;

    public Service_Desk(int deskID) {
        this.deskID = deskID;
        this.currentTicket = new Ticket(0);
        this.available = true;
    }

    public void assignTicket(Ticket ticket) {
        this.currentTicket = ticket;
        this.available = false;
    }

    public void clearDesk() {
        this.available = true;
        this.currentTicket = new Ticket(0);
    }

    public boolean isAvailable() {
        return available;
    }

    public int getDeskID() {
        return deskID;
    }

    public Ticket getCurrentTicket() {
        return currentTicket;
    }
}
