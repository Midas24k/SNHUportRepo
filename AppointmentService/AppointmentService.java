import java.util.HashMap;
import java.util.Map;

/** Stores appointments in memory, indexed by their unique IDs. */
public class AppointmentService {
    private final Map<String, Appointment> appointments = new HashMap<>();

    public void addAppointment(Appointment appointment) {
        if (appointment == null) {
            throw new IllegalArgumentException("Appointment cannot be null");
        }
        if (appointments.putIfAbsent(appointment.getAppointmentId(), appointment) != null) {
            throw new IllegalArgumentException("Duplicate appointment ID");
        }
    }

    public void deleteAppointment(String appointmentId) {
        if (appointments.remove(appointmentId) == null) {
            throw new IllegalArgumentException("Appointment not found");
        }
    }

    public Appointment getAppointment(String appointmentId) {
        return appointments.get(appointmentId);
    }
}
