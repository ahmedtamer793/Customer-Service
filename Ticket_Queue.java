import java.util.LinkedList;
import java.util.Queue;

// Class Ticket_Queue (Manages the queue)
class Ticket_Queue {
    private Queue<Ticket> tickets = new LinkedList<>();
    private int lastTicketNumber = 0;

    public Ticket generateNewTicket() {
        lastTicketNumber++;
        Ticket ticket = new Ticket(lastTicketNumber);
        tickets.add(ticket);
        return ticket;
    }

    public Ticket callNextTicket() {
        if (tickets.isEmpty()) {
            throw new RuntimeException("There's No Tickets In The Queue");
        }
        return tickets.poll();
    }

    public boolean isEmpty() {
        return tickets.isEmpty();
    }

    public int getQueueSize() {
        return tickets.size();
    }

    public int findPosition(int ticketNumber) {
        int position = 0;
        boolean found = false;
        // In Java, we iterate over the queue without destroying it
        for (Ticket t : tickets) {
            position++;
            if (t.getTicketNumber() == ticketNumber) {
                found = true;
                break;
            }
        }
        return found ? position : 0;
    }
}
